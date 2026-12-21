#pragma once

#ifdef USE_ESP32

#include "esphome/components/select/select.h"
#include "esphome/core/component.h"
#include "daikin_madoka.h"

namespace esphome::daikin_madoka {

class VentilationModeSelect : public select::Select, public Component, public Parented<DaikinMadoka> {
 public:
  void dump_config() override;
  void update() override;

 protected:
  void control(const std::string &value) override;
};

}  // namespace esphome::daikin_madoka

#endif
