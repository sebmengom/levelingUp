#pragma once
#include "hardware/adc.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"
#include <iostream>
#include <pico/time.h>
#include <pico/types.h>
namespace registers {
constexpr uint32_t GPIO_OUT_SET_OFFSET = 0x014;
constexpr uint32_t GPIO_OUT_CLR_OFFSET = 0x018;
constexpr uint32_t SIO_B = 0xd0000000;
constexpr uint32_t GPIO_OUT_XOR = 0x01c;
constexpr uint32_t GPIO_OE_SET_OFFSET = 0x024;

} // namespace registers

class Heartbeat {
private:
  uint32_t mask{};
  absolute_time_t lastChange{};

public:
  Heartbeat(uint pin);
  void tick();
};

void initPins(const uint pins[], int count);

void adcStart(uint adcPin, uint inputPin);
