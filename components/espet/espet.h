#pragma once

#include "esphome/core/automation.h"
#include "esphome/core/component.h"
#include "esphome/core/defines.h"
#include "esphome/components/api/custom_api_device.h"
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
  SUB_TEXT_SENSOR(problem)
  SUB_TEXT_SENSOR(room)
#endif

 public:
  void setup() override;
  void loop() override;
  void update() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

  void set_template(const char *text) { this->template_ = text; }
  Trigger<std::string, std::string, float> *get_report_trigger() { return &this->report_trigger_; }

  const Report &report() const { return this->report_; }
#ifdef USE_DISPLAY
  // --- Configuration ---
  void set_display(display::Display *display, int scale, bool round) {
    this->display_ = display;
    this->scale_ = scale;
    this->round_ = round;
  }
  void set_behaviour(int behaviour) { this->behaviour_ = behaviour; }
  void set_rgb(int color) { this->rgb_ = color; }

  // --- For lambdas, actions and debug controls. Names are the ones in the documentation. ---
  /// Play an animation once ("Jump"). Endless ones ("Dance") stop after a few seconds.
  void play(const std::string &animation);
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
  /// Pretend there is a problem: too_cold, too_hot, stale_air, left_open or ok. "" stops pretending.
  void simulate(const std::string &problem, const std::string &room, float value);
#endif

  /// True once Home Assistant has answered, until it stops answering
  bool has_report() const { return this->has_report_; }

 protected:
  void check_link_();
  void on_answer_(std::string data);

  const char *template_{""};
#ifdef USE_DISPLAY
  display::Display *display_{nullptr};
  std::unique_ptr<PetScreen> screen_;
  int scale_{0};
  bool round_{false};
  int behaviour_{pet_core::COMPANION};
  int rgb_{-1};
  int held_{-1};
  std::string eyes_, hat_, background_;
  uint32_t last_frame_{0};
  uint32_t frames_{0}, busy_us_{0}, stats_from_{0};
#endif

  Report report_;
  bool has_report_{false};
  bool linked_{false};
  uint8_t unanswered_{0};
  Trigger<std::string, std::string, float> report_trigger_;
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
#endif

}  // namespace esphome::espet
