#pragma once

#include "esphome/core/automation.h"
#include "esphome/core/component.h"
#include "esphome/core/defines.h"
#include "esphome/core/preferences.h"
#include "esphome/components/api/custom_api_device.h"
#include "esphome/components/api/homeassistant_service.h"
#ifdef USE_LIGHT
#include "esphome/components/light/light_state.h"
#endif
#ifdef USE_SENSOR
#include "esphome/components/sensor/sensor.h"
#endif
#ifdef USE_TEXT_SENSOR
#include "esphome/components/text_sensor/text_sensor.h"
#endif
#include "pet_screen.h"
#include "report.h"

namespace esphome::espet {

/** Asks Home Assistant which room needs attention.
 *
 * update() sends a template to Home Assistant, which renders it and calls this device's
 * own "espet_report" action with the result. on_answer_() receives it.
 */
class ESPet : public PollingComponent, public api::CustomAPIDevice {
#ifdef USE_SENSOR
  SUB_SENSOR(value)
  SUB_SENSOR(severity)
  SUB_SENSOR(rooms)
#endif
#ifdef USE_TEXT_SENSOR
  SUB_TEXT_SENSOR(notification)
  SUB_TEXT_SENSOR(room)
  SUB_TEXT_SENSOR(all_notifications)
  SUB_TEXT_SENSOR(all_good_news)
#endif

 public:
  void setup() override;
  void loop() override;
  void update() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

  void set_template(const char *text) { this->template_ = text; }
  void set_details_template(const char *text) { this->details_template_ = text; }
  /// Writes every sensor to the log: the ones it uses, and why it doesn't use the others
  void list_sensors();
  Trigger<std::string, std::string, float> *get_report_trigger() { return &this->report_trigger_; }

  Trigger<> *get_sleep_trigger() { return &this->sleep_trigger_; }
  Trigger<> *get_wake_trigger() { return &this->wake_trigger_; }

  const Report &report() const { return this->report_; }
#ifdef USE_DISPLAY
  // --- Configuration ---
  void set_display(display::Display *display, int scale, bool round) {
    this->display_ = display;
    this->scale_ = scale;
    this->round_ = round;
  }
#ifdef USE_LIGHT
  void set_backlight(light::LightState *backlight) { this->backlight_ = backlight; }
#endif
  void set_night_brightness(float brightness) { this->night_brightness_ = brightness; }  // 0 to 1
  void set_off_when_away(bool on) { this->off_when_away_ = on; }  // needs a backlight
  void set_sleep(float from, float to) {
    this->sleep_from_ = from;
    this->sleep_to_ = to;
  }
  void set_seasons(bool on) { this->seasons_ = on; }  // hats and wishes on special days
  void add_birthday(const std::string &name, int date) { this->birthdays_.push_back({name, date}); }  // 1224 = 24 December
  void set_welcome(bool on) { this->welcome_ = on; }  // greet people who come home
  void set_repeat(int min, int max) {  // turns before it mentions the same thing again
    this->repeat_min_ = min;
    this->repeat_max_ = max;
  }
  void set_forecast(const char *entity, const char *text) {  // which weather, and what to make of its forecast
    this->forecast_entity_ = entity;
    this->forecast_template_ = text;
  }
  void set_look_ahead_default(bool on) { this->look_ahead_ = this->look_ahead_default_ = on; }
  void set_power(float max, float after) {  // W, and how many seconds above it
    this->power_max_ = max;
    this->power_after_ = after;
  }
  /// Entities of doorbells: an event, or a binary_sensor
  void add_doorbell(const char *entity) { this->doorbells_.push_back({entity, ""}); }
  void set_event_time(float seconds) { this->event_time_ = seconds; }  // how long it shows something, at least
  void set_snooze(float seconds) { this->snooze_ = seconds; }  // how long "got it" lasts
  /// Identifies the YAML options: changing them forgets what was saved on the device
  void set_settings_version(uint32_t version) { this->settings_version_ = version; }

  // --- For lambdas, actions and debug controls. Names are the ones in the documentation. ---
  /// Play an animation once ("Jump"). Endless ones ("Dance") stop after a few seconds.
  void play(const std::string &animation);
  /// What the button does: "got it" during a notification, otherwise it pets the pet
  void press();
  /// Repeat an animation; "Auto" lets the pet decide again.
  void hold(const std::string &animation);
  /// Hold the next animation of the list
  void hold_next();
  /// Show a speech bubble. Without a duration it stays long enough to read.
  void say(const std::string &text, float seconds = 0);
  void set_color(const std::string &name_or_hex);
  void set_eyes(const std::string &name);
  void set_hat(const std::string &name);
  void set_background(const std::string &name);
  void set_behaviour(const std::string &name);
  void set_pet_size(float percent);         // 50 to 150
  void set_background_size(float percent);  // 100 to 200
  void set_animation_interval(float seconds);
  void set_good_news(bool on);              // also say when things are fine
  void set_look_ahead(bool on);             // say that rain is coming when something is open
  bool get_look_ahead() const { return this->look_ahead_; }
  // The current settings, for the controls in packages/settings.yaml
  std::string get_color() const;            // a name, or "#RRGGBB"
  std::string get_eyes() const { return pet_core::EYES[this->settings_.eyes].name; }
  std::string get_hat() const { return pet_core::HATS[this->settings_.hat].name; }
  std::string get_background() const { return pet_core::SCENE_INFO[this->settings_.background].name; }
  std::string get_behaviour() const { return pet_core::CHARACTERS[this->settings_.behaviour].name; }
  float get_pet_size() const { return this->settings_.pet_size; }
  float get_background_size() const { return this->settings_.background_size; }
  bool get_good_news() const { return this->settings_.good_news; }
  float get_animation_interval() const { return this->settings_.interval; }
  /// "How is the house?" Asks Home Assistant and always shows the answer.
  void check();
  /// Pretend there is a notification, such as too_cold, or none with "ok". "" stops pretending.
  void simulate(const std::string &notification, const std::string &room, float value);
  /// Pretend a weather condition and an hour of the day (13.5 = 13:30). "" and -1 use the real ones.
  void simulate_day(const std::string &weather, float hour);
#endif

  /// True once Home Assistant has answered, until it stops answering
  bool has_report() const { return this->has_report_; }

 protected:
  void check_link_();
  void on_answer_(std::string data);
  void on_details_(std::string data);
  void ask_(const char *text, const char *answer_to);

  const char *template_{""};
  const char *details_template_{""};
  std::string details_;
#ifdef USE_DISPLAY
  display::Display *display_{nullptr};
  std::unique_ptr<PetScreen> screen_;
#ifdef USE_LIGHT
  light::LightState *backlight_{nullptr};
#endif
  float night_brightness_{0.4f};
  int scale_{0};
  bool round_{false};
  // Everything that can be changed on the device. Kept in flash.
  struct Settings {
    int32_t rgb;
    uint8_t behaviour, eyes, hat, background, good_news;
    float pet_size, background_size, interval;
  };
  void apply_(bool save);
  void pretend_();
  void dim_(bool quiet);
  void leave_(bool away);
  Settings settings_{(int32_t) pet_core::COLORS[0].rgb, 0, 0, 3, 0, 1, 100, 100, 15};
  ESPPreferenceObject saved_;
  uint32_t settings_version_{0};
  float sleep_from_{22}, sleep_to_{8};
  bool welcome_{true};
  int held_{-1};
  bool quiet_{false};
  bool off_when_away_{false}, away_{false}, switched_off_{false};
  bool seasons_{true};
  std::vector<pet_core::Birthday> birthdays_;
  float snooze_{4 * 3600};
  float event_time_{8};
  struct Doorbell {
    const char *entity;
    std::string last;  // its last state
  };
  std::vector<Doorbell> doorbells_;
  void on_doorbell_(Doorbell &doorbell, const std::string &state);
  void ask_forecast_();
  const char *forecast_entity_{""};
  const char *forecast_template_{""};
  uint32_t forecast_asked_{0};
  bool look_ahead_{true}, look_ahead_default_{true};
  ESPPreferenceObject saved_look_ahead_;
  float power_max_{3000}, power_after_{900};
  int repeat_min_{5}, repeat_max_{30};
  // What "got it" was said to. Kept in flash, so a restart doesn't bring the reminders back.
  struct Snoozed {
    uint32_t key[pet_core::Brain::MAX_QUIET];
    uint32_t until[pet_core::Brain::MAX_QUIET];  // seconds since 1970, 0 = empty
  };
  void save_snoozed_();
  ESPPreferenceObject saved_snoozed_;
  std::string fake_notification_, fake_room_, fake_weather_;
  float fake_value_{0}, fake_hour_{-1};
  uint32_t last_frame_{0}, turns_logged_{0};
  uint32_t frames_{0}, busy_us_{0}, stats_from_{0};
#endif

  Report report_;
  bool has_report_{false};
  bool linked_{false};
  uint32_t linked_at_{0};
  uint8_t unanswered_{0};
  uint8_t retries_{0};  // seconds spent waiting for the first answer
  Trigger<std::string, std::string, float> report_trigger_;
  Trigger<> sleep_trigger_, wake_trigger_;
};

#ifdef USE_DISPLAY
template<typename... Ts> class PlayAction : public Action<Ts...>, public Parented<ESPet> {
 public:
  TEMPLATABLE_VALUE(std::string, animation)
  void play(const Ts &...x) override { this->parent_->play(this->animation_.value(x...)); }
};

template<typename... Ts> class SayAction : public Action<Ts...>, public Parented<ESPet> {
 public:
  TEMPLATABLE_VALUE(std::string, message)
  TEMPLATABLE_VALUE(float, duration)
  void play(const Ts &...x) override {
    this->parent_->say(this->message_.value(x...), this->duration_.value_or(x..., 0.0f));
  }
};

template<typename... Ts> class PressAction : public Action<Ts...>, public Parented<ESPet> {
 public:
  void play(const Ts &...x) override { this->parent_->press(); }
};

template<typename... Ts> class CheckAction : public Action<Ts...>, public Parented<ESPet> {
 public:
  void play(const Ts &...x) override { this->parent_->check(); }
};
#endif

}  // namespace esphome::espet
