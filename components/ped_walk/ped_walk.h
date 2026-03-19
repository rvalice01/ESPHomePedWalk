#pragma once

#include "esphome/core/component.h"
#include "esphome/components/api/custom_api_device.h"
#include <Arduino.h>

#define PED_WALK_DW_SOLID     20
#define PED_WALK_W_SOLID      40
#define PED_WALK_FLASH_CYCLE  20

namespace esphome {
namespace ped_walk {

class PedWalk : public Component, public api::CustomAPIDevice {
 public:
  static const uint8_t W = 33;
  static const uint8_t DW = 32;

  void setup() override;
  void loop() override;

 protected:
  void task_500ms_();
};

}  // namespace ped_walk
}  // namespace esphome