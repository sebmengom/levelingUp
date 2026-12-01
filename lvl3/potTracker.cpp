#include "potTracker.h"
#include "board.h"
#include <hardware/adc.h>
#include <iostream>
#include <string>

volatile uint32_t *out_set = reinterpret_cast<volatile uint32_t *>(
    registers::SIO_B + registers::GPIO_OUT_SET_OFFSET);
volatile uint32_t *out_clr = reinterpret_cast<volatile uint32_t *>(
    registers::SIO_B + registers::GPIO_OUT_CLR_OFFSET);

PotTracker::PotTracker(uint adcPin, uint inputPin, std::string inputType,
                       bool barStatus) {
  pin = adcPin;
  input = inputPin;
  adcStart(pin, input);
  type = inputType;
  showBar = barStatus;
}
void PotTracker::potLevel() {

  if (get_absolute_time() - lastChangeCounter > 25000) {
    adc_select_input(input);
    adc_read();
    uint16_t raw = adc_read();
    float voltage = raw * 3.3 / 4096;
    if (showBar) {
      ledsOn = raw / 819;
      if (ledsOn > 4) {
        ledsOn = 4;
      }
      uint32_t strip = (1u << ledsOn) - 1;

      *out_clr = masks::COUNTER_MASK;
      *out_set = strip << 14;
    } else if (type == "ldr") {
      if (raw < 1900) {
        clearMaskShiftBit(masks::LDR_MASK, 19);
      } else {
        *out_clr = masks::LDR_MASK;
      }
    } else if (type == "temp") {
      int mV = (raw * 3300) / 4095;
      int celsius = (mV / 10) - 6;
      std::cout << "LM Temp: " << celsius << '\n';
      if (celsius <= 19) {
        clearMaskShiftBit(masks::TEMP_MASK, 10);
      } else if (celsius >= 22) {
        clearMaskShiftBit(masks::TEMP_MASK, 12);
      } else {
        clearMaskShiftBit(masks::TEMP_MASK, 11);
      }
    } else {
      int temp = 27 - (voltage - 0.706) / 0.001721;
      std::cout << "Inside TEMP: " << temp << '\n';
    }
    std::cout << type << ": " << raw << '\n';
    lastChangeCounter = get_absolute_time();
  }
}

void clearMaskShiftBit(const uint32_t mask, uint pin) {
  *out_clr = mask;
  *out_set = 1u << pin;
}
