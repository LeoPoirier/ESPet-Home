#include "espet.h"

#include <algorithm>
#include <cmath>

#include "esphome/core/application.h"
#include "esphome/core/log.h"

namespace esphome::espet {

static const char *const TAG = "espet";
static const char *const ACTION = "espet_report";

void ESPet::setup() {
  this->register_service(&ESPet::on_answer_, ACTION, {"data"});
#ifdef USE_DISPLAY
  if (this->display_ != nullptr) {
    App.set_loop_interval(5);  // the usual 16 ms would make the animations uneven
    this->screen_ = std::make_unique<PetScreen>(this->display_, this->scale_, this->round_);
    this->screen_->brain.behaviour = this->behaviour_;
    const pet_core::Character &character = pet_core::CHARACTERS[this->behaviour_];
    this->screen_->look.color = this->rgb_ >= 0 ? this->rgb_ : pet_core::COLORS[character.color].rgb;
    this->screen_->look.eyes = character.eyes;
    this->screen_->look.hat = character.hat;
    if (!this->eyes_.empty())
      this->set_eyes(this->eyes_);
    if (!this->hat_.empty())
      this->set_hat(this->hat_);
    if (!this->background_.empty())
      this->set_background(this->background_);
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

void ESPet::loop() {
  if (this->screen_ == nullptr)
    return;
  const uint32_t now = millis();
  if (now - this->last_frame_ < 33)  // 30 frames per second
    return;
  this->last_frame_ = now;

  pet_core::Brain &brain = this->screen_->brain;
  brain.setLinked(this->has_report_);
  brain.setReport(this->report_);
  std::string line;
  const uint32_t start = micros();
  if (brain.update(seconds(), line))
    this->say(line);
  this->screen_->draw(seconds());
  this->busy_us_ += micros() - start;
  this->frames_++;
  if (this->stats_from_ == 0) {
    this->stats_from_ = now;
    this->frames_ = this->busy_us_ = 0;
  } else if (now - this->stats_from_ >= 30000) {
    ESP_LOGD(TAG, "%.1f frames per second, %.1f ms each", this->frames_ * 1000.0f / (now - this->stats_from_),
             this->busy_us_ / 1000.0f / this->frames_);
    this->stats_from_ = now;
    this->frames_ = this->busy_us_ = 0;
  }
}

void ESPet::play(const std::string &animation) {
  if (this->screen_ == nullptr)
    return;
  int i = find_name(pet_core::ANIM_INFO, pet_core::ANIMS, animation, "animation");
  if (i >= 0)
    this->screen_->brain.play((pet_core::Anim) i, seconds());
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
  this->rgb_ = rgb;
  if (this->screen_ != nullptr)
    this->screen_->look.color = rgb;
}

// Before setup() the name is only remembered, setup() then applies it
void ESPet::set_eyes(const std::string &name) {
  this->eyes_ = name;
  int i = this->screen_ != nullptr ? find_name(pet_core::EYES, pet_core::EYES_COUNT, name, "eyes") : -1;
  if (i >= 0)
    this->screen_->look.eyes = i;
}

void ESPet::set_hat(const std::string &name) {
  this->hat_ = name;
  int i = this->screen_ != nullptr ? find_name(pet_core::HATS, pet_core::HATS_COUNT, name, "hat") : -1;
  if (i >= 0)
    this->screen_->look.hat = i;
}

void ESPet::set_background(const std::string &name) {
  this->background_ = name;
  int i = this->screen_ != nullptr ? find_name(pet_core::SCENE_INFO, pet_core::SCENES, name, "background") : -1;
  if (i >= 0)
    this->screen_->set_scene(i);
}

void ESPet::set_behaviour(const std::string &name) {
  int i = find_name(pet_core::CHARACTERS, pet_core::BEHAVIOURS, name, "behaviour");
  if (i < 0)
    return;
  this->behaviour_ = i;
  if (this->screen_ == nullptr)
    return;
  const pet_core::Character &character = pet_core::CHARACTERS[i];
  this->screen_->brain.behaviour = i;
  this->screen_->look = {pet_core::COLORS[character.color].rgb, character.eyes, character.hat};
}

void ESPet::simulate(const std::string &problem, const std::string &room, float value) {
  if (this->screen_ == nullptr)
    return;
  Report report;
  report.problem = problem;
  report.room = room;
  report.value = value;
  this->screen_->brain.simulate(report);
}
#else
void ESPet::loop() {}
#endif

void ESPet::check_link_() {
  bool linked = api::global_api_server->is_connected(true);
  if (linked && !this->linked_) {
    // Home Assistant needs a moment to register our action after connecting
    this->set_timeout("first", 3000, [this]() { this->update(); });
  } else if (!linked && this->linked_) {
    this->has_report_ = false;
    this->unanswered_ = 0;
  }
  this->linked_ = linked;
}

void ESPet::update() {
  if (!this->linked_)
    return;

  if (this->unanswered_ >= 2) {
    this->has_report_ = false;
    this->status_set_warning();
    ESP_LOGW(TAG, "Home Assistant is not answering. In its ESPHome integration, open this device's options and "
                  "allow it to perform Home Assistant actions.");
  } else {
    this->unanswered_++;
  }

  // Home Assistant names our action esphome.<device_name>_<action>
  std::string action = std::string(App.get_name().c_str());
  std::replace(action.begin(), action.end(), '-', '_');
  action = "esphome." + action + "_" + ACTION;

  api::HomeassistantActionRequest request;
  request.service = ProgmemStringRef(StringRef(action));
  request.data_template.init(1);
  auto &field = request.data_template.emplace_back();
  field.key = ProgmemStringRef(StringRef("data"));
  field.value = ProgmemStringRef(StringRef(this->template_));
  api::global_api_server->send_homeassistant_action(request);
}

void ESPet::on_answer_(std::string data) {
  Report report;
  if (!parse_report(data, report)) {
    ESP_LOGW(TAG, "Answer not understood: '%s'", data.c_str());
    return;
  }
  this->report_ = report;
  this->has_report_ = true;
  this->unanswered_ = 0;
  this->status_clear_warning();
  ESP_LOGD(TAG, "%s, room '%s', value %.1f, severity %.2f, %d rooms watched", report.problem.c_str(),
           report.room.c_str(), report.value, report.severity, report.rooms);
  if (report.rooms == 0)
    ESP_LOGW(TAG, "No usable sensors found. Are they assigned to areas in Home Assistant?");

#ifdef USE_TEXT_SENSOR
  if (this->problem_text_sensor_ != nullptr)
    this->problem_text_sensor_->publish_state(report.problem);
  if (this->room_text_sensor_ != nullptr)
    this->room_text_sensor_->publish_state(report.room);
#endif
#ifdef USE_SENSOR
  if (this->value_sensor_ != nullptr)
    this->value_sensor_->publish_state(report.problem == "ok" ? NAN : report.value);
  if (this->severity_sensor_ != nullptr)
    this->severity_sensor_->publish_state(report.severity);
  if (this->rooms_sensor_ != nullptr)
    this->rooms_sensor_->publish_state(report.rooms);
#endif
  this->report_trigger_.trigger(report.problem, report.room, report.value);
}

void ESPet::dump_config() {
  ESP_LOGCONFIG(TAG, "ESPet:");
  LOG_UPDATE_INTERVAL(this);
#ifdef USE_DISPLAY
  if (this->screen_ != nullptr) {
    ESP_LOGCONFIG(TAG, "  Screen: %dx%d, %d screen pixels per art pixel\n  Behaviour: %s", this->display_->get_width(),
                  this->display_->get_height(), this->screen_->get_scale(), pet_core::CHARACTERS[this->behaviour_].name);
  }
#endif
}

}  // namespace esphome::espet
