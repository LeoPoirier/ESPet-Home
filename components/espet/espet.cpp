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
  this->set_interval("link", 1000, [this]() { this->check_link_(); });
}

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
}

}  // namespace esphome::espet
