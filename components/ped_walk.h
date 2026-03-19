#pragma once

#include "esphome/core/component.h"
#include "esphome/components/api/custom_api_device.h"
#include <Arduino.h>

namespace esphome {
namespace ped_walk_1 {

class PedWalk1 : public Component, public api::CustomAPIDevice {
 public:
  static const uint8_t W = 33;
  static const uint8_t DW = 32;

  void setup() override;
  void loop() override;

 protected:
  void task_500ms_();
};

}  // namespace ped_walk_1
}  // namespace esphome