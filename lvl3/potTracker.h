#pragma once
#include "board.h"
#include "hardware/adc.h"
#include <cstdint>
#include <iostream>
#include <pico/stdio.h>
#include <pico/time.h>
#include <pico/types.h>
#include <string>
namespace masks {

const uint32_t COUNTER_MASK = (1u << 14) | (1u << 15) | (1u << 16) | (1u << 17);
const uint32_t LDR_MASK = (1u << 19);
const uint32_t TEMP_MASK = (1u << 10) | (1u << 11) | (1u << 12);
const uint32_t XOR_MASK = (1u << 18);
} // namespace masks
class PotTracker {
private:
  uint pin{};
  absolute_time_t lastChangeCounter{};
  int ledsOn{0};
  uint input{};
  std::string type{};
  bool showBar{};

public:
  PotTracker(uint adcPin, uint inputPin, std::string type, bool showBar);
  void potLevel();
};

void clearMaskShiftBit(const uint32_t mask, uint pin);
