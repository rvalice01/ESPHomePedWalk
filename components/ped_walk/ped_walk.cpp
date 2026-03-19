#include "ped_walk.h"
#include "esphome/core/log.h"

namespace esphome {
namespace ped_walk {

static const char *const TAG = "ped_walk";

void PedWalk::setup() {
  pinMode(W, OUTPUT);
  pinMode(DW, OUTPUT);
  digitalWrite(DW, LOW);
  digitalWrite(W, LOW);
  //ESP_LOGI(TAG, "PedWalk setup()");
}

void PedWalk::loop() {
  static unsigned long previous_time = 0;

  const unsigned long current_time = millis();
  const unsigned long delta_time = current_time - previous_time;

  if (delta_time >= 500) {
    this->task_500ms_();
    previous_time = current_time;
  }
}

void PedWalk::task_500ms_() {
  static int cycle_state = 0;
  static int flash_cycle_counter = 0;
  static int solid_DW_counter = 0;
  static int solid_W_counter = 0;
  //ESP_LOGD(TAG, "cycle_state=%d", cycle_state);

  switch (cycle_state) {
    case 0:
      digitalWrite(W, LOW);
      digitalWrite(DW, HIGH);
      cycle_state = 1;
      break;

    case 1:
      digitalWrite(DW, LOW);
      cycle_state = 0;
      flash_cycle_counter++;
      if (flash_cycle_counter >= PED_WALK_FLASH_CYCLE) {
        cycle_state = 3;
        flash_cycle_counter = 0;
      }
      break;

    case 3:
      digitalWrite(DW, HIGH);
      solid_DW_counter++;
      if (solid_DW_counter > PED_WALK_DW_SOLID) {
        cycle_state = 4;
        solid_DW_counter = 0;
      }
      break;

    case 4:
      digitalWrite(DW, LOW);
      digitalWrite(W, HIGH);
      solid_W_counter++;
      if (solid_W_counter > PED_WALK_W_SOLID) {
        cycle_state = 0;
        solid_W_counter = 0;
      }
      break;

    default:
      ESP_LOGD(TAG, "DEFAULT");
      break;
  }
}

}  // namespace ped_walk
}  // namespace esphome