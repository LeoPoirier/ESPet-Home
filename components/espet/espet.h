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
  void update() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

  void set_template(const char *text) { this->template_ = text; }
  Trigger<std::string, std::string, float> *get_report_trigger() { return &this->report_trigger_; }

  const Report &report() const { return this->report_; }
  /// True once Home Assistant has answered, until it stops answering
  bool has_report() const { return this->has_report_; }

 protected:
  void check_link_();
  void on_answer_(std::string data);

  const char *template_{""};
  Report report_;
  bool has_report_{false};
  bool linked_{false};
  uint8_t unanswered_{0};
  Trigger<std::string, std::string, float> report_trigger_;
};

}  // namespace esphome::espet
