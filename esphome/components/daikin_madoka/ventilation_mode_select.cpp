#include "ventilation_mode_select.h"
#include "esphome/core/log.h"

#ifdef USE_ESP32

namespace esphome::daikin_madoka {

static const char *const TAG = "daikin_madoka.select";

static const char *const MODE_AUTO = "auto";
static const char *const MODE_RECOVERY = "recupero";
static const char *const MODE_BYPASS = "bypass";

void VentilationModeSelect::setup() {
  if (this->parent_ != nullptr) {
    this->parent_->add_on_ventilation_mode_callback([this](uint8_t mode) {
      switch (mode) {
        case 0: this->publish_state(MODE_AUTO); break;
        case 1: this->publish_state(MODE_RECOVERY); break;
        case 2: this->publish_state(MODE_BYPASS); break;
      }
    });
  }
}

void VentilationModeSelect::dump_config() {
  LOG_SELECT("", "Daikin Madoka Ventilation Mode", this);
}

void VentilationModeSelect::control(const std::string &value) {
  if (this->parent_ == nullptr)
    return;
  if (value == MODE_AUTO) {
    this->parent_->set_ventilation_mode(0);
  } else if (value == MODE_RECOVERY) {
    this->parent_->set_ventilation_mode(1);
  } else if (value == MODE_BYPASS) {
    this->parent_->set_ventilation_mode(2);
  } else {
    ESP_LOGW(TAG, "Unknown ventilation mode: %s", value.c_str());
    return;
  }
  this->publish_state(value);
}

}  // namespace esphome::daikin_madoka

#endif