#include "espet.h"

#include <algorithm>
#include <cmath>

#include "esphome/core/application.h"
#include "esphome/core/helpers.h"
#include "esphome/core/log.h"

namespace esphome::espet {

static const char *const TAG = "espet";
static const char *const ACTION = "espet_report";
static const char *const DETAILS_ACTION = "espet_details";

void ESPet::setup() {
  this->register_service(&ESPet::on_answer_, ACTION, {"data"});
  this->register_service(&ESPet::on_details_, DETAILS_ACTION, {"data"});
#ifdef USE_DISPLAY
  if (this->display_ != nullptr) {
    App.set_loop_interval(5);  // the usual 16 ms would make the animations uneven
    this->screen_ = std::make_unique<PetScreen>(this->display_, this->scale_, this->round_);
    this->screen_->brain.seasons = this->seasons_;
    this->screen_->brain.birthdays = this->birthdays_;
    this->screen_->brain.snooze = this->snooze_;
    this->screen_->brain.eventTime = this->event_time_;
#ifdef USE_API_HOMEASSISTANT_STATES
    for (size_t i = 0; i < this->doorbells_.size(); i++)
      api::global_api_server->subscribe_home_assistant_state(
          std::string(this->doorbells_[i].entity), optional<std::string>(),
          std::function<void(StringRef)>(
              [this, i](StringRef state) { this->on_doorbell_(this->doorbells_[i], state.str()); }));
#endif
    this->screen_->brain.powerMax = this->power_max_;
    this->screen_->brain.powerAfter = this->power_after_;
    // Changing it in the YAML forgets what was chosen on the device
    this->saved_look_ahead_ =
        global_preferences->make_preference<bool>(fnv1_hash("espet_look_ahead") + this->look_ahead_default_, true);
    bool look_ahead;
    if (this->saved_look_ahead_.load(&look_ahead))
      this->look_ahead_ = look_ahead;
    this->screen_->brain.lookAhead = this->look_ahead_;
    this->screen_->brain.repeatMin = this->repeat_min_;
    this->screen_->brain.repeatMax = this->repeat_max_;
    this->screen_->brain.sleepFrom = this->sleep_from_;
    this->screen_->brain.sleepTo = this->sleep_to_;
    this->screen_->brain.welcome = this->welcome_;
    this->saved_ = global_preferences->make_preference<Settings>(fnv1_hash("espet") ^ this->settings_version_, true);
    Settings saved;
    if (this->saved_.load(&saved) && saved.behaviour < pet_core::BEHAVIOURS && saved.eyes < pet_core::EYES_COUNT &&
        saved.hat < pet_core::HATS_COUNT && saved.background < pet_core::SCENES)
      this->settings_ = saved;
    this->apply_(false);
    this->saved_snoozed_ = global_preferences->make_preference<Snoozed>(fnv1_hash("espet_snoozed"), true);
    Snoozed snoozed;
    if (this->saved_snoozed_.load(&snoozed)) {
      std::vector<pet_core::Brain::Quiet> list;
      for (size_t i = 0; i < pet_core::Brain::MAX_QUIET; i++)
        if (snoozed.until[i] != 0)
          list.push_back({snoozed.key[i], (double) snoozed.until[i]});
      this->screen_->brain.restoreQuiet(list);
    }
  }
#endif
  this->set_interval("link", 1000, [this]() { this->check_link_(); });
}

#ifdef USE_DISPLAY
static float seconds() { return millis() / 1000.0f; }

// Finds a name in one of the pet's lists, ignoring case and "_" versus " "
template<typename T> static int find_name(const T *list, int count, const std::string &name, const char *what) {
  for (int i = 0; i < count; i++) {
    const char *a = list[i].name;
    const char *b = name.c_str();
    while (*a && *b && (*a == ' ' ? '_' : tolower(*a)) == (*b == ' ' ? '_' : tolower(*b))) {
      a++;
      b++;
    }
    if (!*a && !*b)
      return i;
  }
  ESP_LOGW(TAG, "Unknown %s: '%s'", what, name.c_str());
  return -1;
}

void ESPet::save_snoozed_() {
  Snoozed snoozed{};
  size_t i = 0;
  for (auto &quiet : this->screen_->brain.quietList()) {
    snoozed.key[i] = quiet.key;
    snoozed.until[i++] = (uint32_t) quiet.until;
  }
  this->saved_snoozed_.save(&snoozed);
}

void ESPet::loop() {
  if (this->screen_ == nullptr)
    return;
  const uint32_t now = millis();
  if (now - this->last_frame_ < 33)  // 30 frames per second
    return;
  this->last_frame_ = now - this->last_frame_ < 66 ? this->last_frame_ + 33 : now;  // keeps the pace even

  pet_core::Brain &brain = this->screen_->brain;
  brain.setLinked(this->has_report_);
  std::string line;
  const uint32_t start = micros();
  if (brain.update(seconds(), line))
    this->say(line, brain.sayTime(line));
  if (!brain.diary.empty()) {
    ESP_LOGI(TAG, "%s", brain.diary.c_str());
    brain.diary.clear();
    const uint32_t *turns = brain.turns;
    const uint32_t all = turns[brain.TOLD] + turns[brain.SHARED] + turns[brain.WEATHER] + turns[brain.SPECIAL] + turns[brain.CUTE];
    if (all != this->turns_logged_ && all % 20 == 0) {  // about every 5 minutes
      ESP_LOGI(TAG, "Its %u turns so far: %u%% messages, %u%% good news, %u%% weather, %u%% special days, %u%% something cute",
               (unsigned) all, (unsigned) (turns[brain.TOLD] * 100 / all), (unsigned) (turns[brain.SHARED] * 100 / all),
               (unsigned) (turns[brain.WEATHER] * 100 / all), (unsigned) (turns[brain.SPECIAL] * 100 / all),
               (unsigned) (turns[brain.CUTE] * 100 / all));
      this->turns_logged_ = all;
    }
  }
  if (brain.quietChanged) {
    brain.quietChanged = false;
    this->save_snoozed_();
  }
  this->screen_->draw(seconds());
  const bool quiet = brain.quiet(seconds());
  if (quiet != this->quiet_) {
    this->quiet_ = quiet;
    ESP_LOGD(TAG, quiet ? "Good night" : "Wakes up");
    this->dim_(quiet);
    (quiet ? this->sleep_trigger_ : this->wake_trigger_).trigger();
  }
  const bool away = this->off_when_away_ && this->has_report_ && brain.nobodyHome(seconds());
  if (away != this->away_) {
    this->away_ = away;
    this->leave_(away);
  }
  this->busy_us_ += micros() - start;
  this->frames_++;
  if (this->stats_from_ == 0) {
    this->stats_from_ = now;
    this->frames_ = this->busy_us_ = 0;
  } else if (now - this->stats_from_ >= 60000) {
    ESP_LOGD(TAG, "%.1f frames per second, %.1f ms each: draw %.1f, send %.1f. Background %.1f ms",
             this->frames_ * 1000.0f / (now - this->stats_from_), this->busy_us_ / 1000.0f / this->frames_,
             this->screen_->draw_us / 1000.0f / this->frames_, this->screen_->send_us / 1000.0f / this->frames_,
             this->screen_->background_us / 1000.0f);
    this->screen_->draw_us = this->screen_->send_us = 0;
    this->stats_from_ = now;
    this->frames_ = this->busy_us_ = 0;
  }
}

// Switches the screen off when everybody is out, and on again when someone is back. If you switched it
// yourself in the meantime, that counts.
void ESPet::leave_(bool away) {
#ifdef USE_LIGHT
  if (this->backlight_ == nullptr)
    return;
  const bool on = this->backlight_->remote_values.is_on();
  if (away ? !on : (on || !this->switched_off_)) {
    this->switched_off_ = false;
    return;
  }
  this->switched_off_ = away;
  ESP_LOGD(TAG, away ? "Everybody is out: screen off" : "Screen on");
  auto call = away ? this->backlight_->turn_off() : this->backlight_->turn_on();
  if (!away)
    call.set_brightness(this->quiet_ ? this->night_brightness_ : 1.0f);
  call.set_transition_length(1000);
  call.set_save(false);
  call.perform();
#endif
}

// Dims the screen while the pet sleeps, unless you switched it off yourself
void ESPet::dim_(bool quiet) {
#ifdef USE_LIGHT
  if (this->backlight_ == nullptr || !this->backlight_->remote_values.is_on())
    return;
  auto call = this->backlight_->turn_on();
  call.set_brightness(quiet ? this->night_brightness_ : 1.0f);
  call.set_transition_length(quiet ? 5000 : 1000);
  call.set_save(false);
  call.perform();
#endif
}

void ESPet::play(const std::string &animation) {
  if (this->screen_ == nullptr)
    return;
  int i = find_name(pet_core::ANIM_INFO, pet_core::ANIMS, animation, "animation");
  if (i >= 0)
    this->screen_->brain.play((pet_core::Anim) i, seconds());
}

void ESPet::press() {
  if (this->screen_ != nullptr && !this->screen_->brain.gotIt(seconds()))
    this->play("petting");
}

// The state of an event is when it happened last; a binary sensor is on for a moment
void ESPet::on_doorbell_(Doorbell &doorbell, const std::string &state) {
  if (state.empty() || state == "unknown" || state == "unavailable" || state == doorbell.last)
    return;
  doorbell.last = state;
  // Home Assistant also sends it after connecting, which doesn't mean that someone rings now
  if (state == "off" || !this->linked_ || millis() - this->linked_at_ < 5000)
    return;
  ESP_LOGD(TAG, "The doorbell rings: %s", doorbell.entity);
  this->screen_->brain.ring(seconds());
}

void ESPet::hold(const std::string &animation) {
  if (this->screen_ == nullptr)
    return;
  if (animation == "Auto" || animation.empty()) {
    this->held_ = -1;
    this->screen_->brain.release(seconds());
    return;
  }
  int i = find_name(pet_core::ANIM_INFO, pet_core::ANIMS, animation, "animation");
  if (i < 0)
    return;
  this->held_ = i;
  this->screen_->brain.hold((pet_core::Anim) i, seconds());
  ESP_LOGD(TAG, "Animation %d: %s", i + 1, pet_core::ANIM_INFO[i].name);
}

void ESPet::hold_next() { this->hold(pet_core::ANIM_INFO[(this->held_ + 1) % pet_core::ANIMS].name); }

void ESPet::say(const std::string &text, float duration) {
  if (this->screen_ == nullptr)
    return;
  ESP_LOGD(TAG, "Says: %s", text.c_str());
  this->screen_->say(text, seconds(), duration > 0 ? duration : pet_core::Bubble::readingTime(text));
}

void ESPet::set_color(const std::string &name_or_hex) {
  int rgb = -1;
  if (name_or_hex.size() == 7 && name_or_hex[0] == '#') {
    rgb = strtol(name_or_hex.c_str() + 1, nullptr, 16);
  } else {
    int i = find_name(pet_core::COLORS, pet_core::COLORS_COUNT, name_or_hex, "color");
    if (i >= 0)
      rgb = pet_core::COLORS[i].rgb;
  }
  if (rgb < 0)
    return;
  this->settings_.rgb = rgb;
  this->apply_(true);
}

std::string ESPet::get_color() const {
  for (auto &color : pet_core::COLORS)
    if ((int32_t) color.rgb == this->settings_.rgb)
      return color.name;
  char hex[8];
  snprintf(hex, sizeof(hex), "#%06X", (unsigned) this->settings_.rgb);
  return hex;
}

void ESPet::set_eyes(const std::string &name) {
  int i = find_name(pet_core::EYES, pet_core::EYES_COUNT, name, "eyes");
  if (i < 0)
    return;
  this->settings_.eyes = i;
  this->apply_(true);
}

void ESPet::set_hat(const std::string &name) {
  int i = find_name(pet_core::HATS, pet_core::HATS_COUNT, name, "hat");
  if (i < 0)
    return;
  this->settings_.hat = i;
  if (this->screen_ != nullptr)
    this->screen_->brain.keepOwnHat();
  this->apply_(true);
}

void ESPet::set_background(const std::string &name) {
  int i = find_name(pet_core::SCENE_INFO, pet_core::SCENES, name, "background");
  if (i < 0)
    return;
  this->settings_.background = i;
  this->apply_(true);
}

// A behaviour comes with its own look, except varied
void ESPet::set_behaviour(const std::string &name) {
  int i = find_name(pet_core::CHARACTERS, pet_core::BEHAVIOURS, name, "behaviour");
  if (i < 0)
    return;
  const pet_core::Character &character = pet_core::CHARACTERS[i];
  this->settings_.behaviour = i;
  if (i != pet_core::VARIED) {
    this->settings_.rgb = pet_core::COLORS[character.color].rgb;
    this->settings_.eyes = character.eyes;
    this->settings_.hat = character.hat;
  }
  this->apply_(true);
}

void ESPet::set_pet_size(float percent) {
  this->settings_.pet_size = clamp(percent, 50.0f, 150.0f);
  this->apply_(true);
}

void ESPet::set_background_size(float percent) {
  this->settings_.background_size = clamp(percent, 100.0f, 200.0f);
  this->apply_(true);
}

void ESPet::set_animation_interval(float seconds) {
  this->settings_.interval = clamp(seconds, 3.0f, 3600.0f);
  this->apply_(true);
}

void ESPet::set_good_news(bool on) {
  this->settings_.good_news = on;
  this->apply_(true);
}

void ESPet::set_look_ahead(bool on) {
  this->look_ahead_ = on;
  this->forecast_asked_ = 0;
  if (this->screen_ == nullptr)
    return;
  this->screen_->brain.lookAhead = on;
  this->saved_look_ahead_.save(&on);
}

// Every 15 minutes. Not every weather entity has an hourly forecast: without one it just doesn't look ahead.
void ESPet::ask_forecast_() {
  const uint32_t now = millis();
  if (!this->look_ahead_ || this->screen_ == nullptr || this->forecast_entity_[0] == 0 ||
      (this->forecast_asked_ != 0 && now - this->forecast_asked_ < 15 * 60 * 1000))
    return;
  this->forecast_asked_ = now | 1;

  api::HomeassistantActionRequest request;
  request.service = ProgmemStringRef(StringRef("weather.get_forecasts"));
  request.data.init(1);
  auto &type = request.data.emplace_back();
  type.key = ProgmemStringRef(StringRef("type"));
  type.value = ProgmemStringRef(StringRef("hourly"));
  request.data_template.init(1);
  auto &entity = request.data_template.emplace_back();
  entity.key = ProgmemStringRef(StringRef("entity_id"));
  entity.value = ProgmemStringRef(StringRef(this->forecast_entity_));
  request.call_id = api::global_api_server->next_action_response_call_id();
  request.wants_response = true;
  request.response_template = StringRef(this->forecast_template_);
  const bool sent = api::global_api_server->send_homeassistant_action(request);
  api::global_api_server->register_action_response_callback(
      request.call_id, sent, [this](const api::ActionResponse &response) {
        const int minutes = response.is_success() ? (response.get_json()["response"] | -1) : -1;
        if (response.is_success()) {
          ESP_LOGD(TAG, minutes < 0 ? "No rain in the next two hours" : "Rain in %d minutes", minutes);
        } else {
          ESP_LOGD(TAG, "No hourly weather forecast: %s", response.get_error_message().c_str());
        }
        this->screen_->brain.setForecast(minutes, seconds());
      });
}

// Before setup() there is no screen yet: setup() applies the settings
void ESPet::apply_(bool save) {
  if (this->screen_ == nullptr)
    return;
  const Settings &s = this->settings_;
  this->screen_->look = {(uint32_t) s.rgb, s.eyes, s.hat};
  this->screen_->brain.behaviour = s.behaviour;
  this->screen_->brain.interval = s.interval;
  this->screen_->brain.goodNews = s.good_news;
  this->screen_->pet_size = s.pet_size / 100;
  this->screen_->set_scene(s.background, s.background_size / 100);
  if (save)
    this->saved_.save(&s);
}

void ESPet::check() {
  if (this->screen_ != nullptr && !this->screen_->brain.check(seconds()))
    return;
  this->held_ = -1;
  this->unanswered_ = 0;  // someone is asking, so give Home Assistant a fair chance
  this->update();
}

void ESPet::simulate(const std::string &notification, const std::string &room, float value) {
  this->fake_notification_ = notification;
  this->fake_room_ = room;
  this->fake_value_ = value;
  this->pretend_();
}

void ESPet::simulate_day(const std::string &weather, float hour) {
  this->fake_weather_ = weather;
  this->fake_hour_ = hour;
  this->pretend_();
}

// Replaces only the parts that are being pretended
void ESPet::pretend_() {
  if (this->screen_ == nullptr)
    return;
  if (this->fake_notification_.empty() && this->fake_weather_.empty() && this->fake_hour_ < 0) {
    this->screen_->brain.stopSimulating();
    return;
  }
  Report report = this->report_;
  if (!this->fake_notification_.empty()) {
    report.notifications.clear();
    report.goodNews.clear();
  }
  if (!this->fake_notification_.empty() && this->fake_notification_ != "ok") {
    bool good = this->fake_notification_.rfind("good_", 0) == 0 || this->fake_notification_ == "all_closed";
    (good ? report.goodNews : report.notifications)
        .push_back({this->fake_notification_, this->fake_room_, this->fake_value_, good ? 0.0f : 2.0f});
  }
  if (!this->fake_weather_.empty()) {
    report.weather = this->fake_weather_;
    if (std::isnan(report.outside))
      report.outside = 12;
  }
  if (this->fake_hour_ >= 0)
  {
    report.hour = this->fake_hour_;
    report.sun = NAN;  // it follows from the hour
  }
  this->screen_->brain.simulate(report, seconds());
}
#else
void ESPet::loop() {}
#endif

void ESPet::check_link_() {
  bool linked = api::global_api_server->is_connected(true);
  if (linked && !this->linked_) {
    this->linked_at_ = millis();
    this->retries_ = 0;
  } else if (linked && !this->has_report_ && ++this->retries_ <= 30) {
    if (this->retries_ % 5 == 3)  // the first question often comes before Home Assistant is ready
      this->update();
  } else if (!linked && this->linked_) {
    this->has_report_ = false;
    this->unanswered_ = 0;
  }
  this->linked_ = linked;
}

void ESPet::update() {
  if (!this->linked_)
    return;

  if (this->unanswered_ >= (this->has_report_ ? 2 : 4)) {
    this->has_report_ = false;
    this->status_set_warning();
    ESP_LOGW(TAG, "Home Assistant is not answering. In its ESPHome integration, open this device's options and "
                  "allow it to perform Home Assistant actions.");
  } else {
    this->unanswered_++;
  }

  this->ask_(this->template_, ACTION);
}

void ESPet::list_sensors() {
  if (this->linked_) {
    ESP_LOGI(TAG, "Asking Home Assistant for the list of sensors...");
    this->ask_(this->details_template_, DETAILS_ACTION);
  } else {
    ESP_LOGW(TAG, "Not connected to Home Assistant");
  }
}

// One line at a time, so none gets lost on the way to the web page
void ESPet::on_details_(std::string data) {
  this->details_ = std::move(data);
  this->set_interval("details", 50, [this]() {
    size_t end = this->details_.find('\n');
    std::string line = this->details_.substr(0, end);
    if (!line.empty())
      ESP_LOGI(TAG, "%s", line.c_str());
    this->details_.erase(0, end == std::string::npos ? end : end + 1);
    if (this->details_.empty()) {
      this->details_.shrink_to_fit();
      this->cancel_interval("details");
    }
  });
}

// Home Assistant renders the template and calls our action with the result
void ESPet::ask_(const char *text, const char *answer_to) {
  // Home Assistant names our action esphome.<device_name>_<action>
  std::string action = std::string(App.get_name().c_str());
  std::replace(action.begin(), action.end(), '-', '_');
  action = "esphome." + action + "_" + answer_to;

  api::HomeassistantActionRequest request;
  request.service = ProgmemStringRef(StringRef(action));
  request.data_template.init(1);
  auto &field = request.data_template.emplace_back();
  field.key = ProgmemStringRef(StringRef("data"));
  field.value = ProgmemStringRef(StringRef(text));
  api::global_api_server->send_homeassistant_action(request);
}

#ifdef USE_TEXT_SENSOR
// "too_cold Kitchen 14.5, light_on Office 1". Home Assistant accepts no more than 255 letters.
static std::string summary(const std::vector<Notification> &list) {
  std::string text;
  for (auto &n : list) {
    char value[16] = "";  // a battery that is just "low" has none
    if (!std::isnan(n.value))
      snprintf(value, sizeof(value), " %g", n.value);
    std::string item = (text.empty() ? "" : ", ") + n.kind + (n.room.empty() ? "" : " " + n.room) + value;
    if (text.size() + item.size() > 250)
      return text + "...";
    text += item;
  }
  return text.empty() ? "none" : text;
}
#endif

void ESPet::on_answer_(std::string data) {
  Report report;
  if (!parse_report(data, report)) {
    ESP_LOGW(TAG, "Answer not understood: '%s'", data.c_str());
    return;
  }
#ifdef USE_DISPLAY
  if (this->screen_ != nullptr)
    this->screen_->brain.complete(report, seconds());
#endif
  this->report_ = report;
  this->has_report_ = true;
  this->unanswered_ = 0;
  this->status_clear_warning();
  static const Notification NOTHING{"ok", "", NAN, 0};
  const Notification &worst = report.notifications.empty() ? NOTHING : report.notifications[0];
  ESP_LOGD(TAG, "%d rooms watched, %.1f h, weather '%s' %.1f, %d notifications, %d good news", report.rooms, report.hour,
           report.weather.c_str(), report.outside, (int) report.notifications.size(), (int) report.goodNews.size());
  for (auto &p : report.notifications)
    ESP_LOGD(TAG, "  %s, '%s', value %.1f, severity %.2f", p.kind.c_str(), p.room.c_str(), p.value, p.severity);
  for (auto &p : report.goodNews)
    ESP_LOGV(TAG, "  %s, '%s', value %.1f", p.kind.c_str(), p.room.c_str(), p.value);
#ifdef USE_DISPLAY
  if (this->screen_ != nullptr)
    this->screen_->brain.setReport(report, seconds());
  this->ask_forecast_();
#endif
  if (report.rooms == 0)
    ESP_LOGW(TAG, "No usable sensors found. Are they assigned to areas in Home Assistant?");

#ifdef USE_TEXT_SENSOR
  if (this->notification_text_sensor_ != nullptr)
    this->notification_text_sensor_->publish_state(worst.kind);
  if (this->room_text_sensor_ != nullptr)
    this->room_text_sensor_->publish_state(worst.room);
  if (this->all_notifications_text_sensor_ != nullptr)
    this->all_notifications_text_sensor_->publish_state(summary(report.notifications));
  if (this->all_good_news_text_sensor_ != nullptr)
    this->all_good_news_text_sensor_->publish_state(summary(report.goodNews));
#endif
#ifdef USE_SENSOR
  if (this->value_sensor_ != nullptr)
    this->value_sensor_->publish_state(worst.value);
  if (this->severity_sensor_ != nullptr)
    this->severity_sensor_->publish_state(worst.severity);
  if (this->rooms_sensor_ != nullptr)
    this->rooms_sensor_->publish_state(report.rooms);
#endif
  this->report_trigger_.trigger(worst.kind, worst.room, report.notifications.empty() ? 0 : worst.value);
}

void ESPet::dump_config() {
  ESP_LOGCONFIG(TAG, "ESPet:");
  LOG_UPDATE_INTERVAL(this);
#ifdef USE_DISPLAY
  if (this->screen_ != nullptr) {
    ESP_LOGCONFIG(TAG, "  Screen: %dx%d, %d screen pixels per art pixel\n  Behaviour: %s", this->display_->get_width(),
                  this->display_->get_height(), this->screen_->get_scale(), pet_core::CHARACTERS[this->settings_.behaviour].name);
  }
#endif
}

}  // namespace esphome::espet
