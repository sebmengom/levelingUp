#include "board.h"
#include "potTracker.h"
#include <hardware/adc.h>
#include <pico/stdio.h>
#include <pico/time.h>
#include <pico/types.h>
#include <ratio>

int main() {
  stdio_init_all();
  adc_init();
  adc_set_temp_sensor_enabled(true);
  uint pins[8] = {14, 15, 16, 17, 19, 10, 11, 12};
  initPins(pins, 8);
  Heartbeat hb{18};
  PotTracker pot{26, 0, "pot", 1};
  PotTracker ldr{27, 1, "ldr", 0};
  PotTracker tempSensor{28, 2, "temp", 0};
  PotTracker picoTemp{0, 4, "insideTemp", 0};
  while (true) {
    hb.tick();
    pot.potLevel();
    ldr.potLevel();
    tempSensor.potLevel();
    picoTemp.potLevel();
  }
}
