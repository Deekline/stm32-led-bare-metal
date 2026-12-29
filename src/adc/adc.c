#include "rcc.h"
#include "../util/register_utils.h"
#include "../gpio/gpio.h"
#include <stdint.h>

#define ADC1_CR2 (* (volatile uint32_t *) 0x40012008)
#define ADC1_SQR3 (* (volatile uint32_t *) 0x40012034)
#define ADC1_SR (* (volatile uint32_t *) 0x40012000)
#define ADC1_DR (* (volatile uint32_t *) 0x4001204C)


#define ADC1EN 8
#define ADON 0
#define SWSTART 30
#define EOC 1

#define POT_CHANNEL 0

static void enable_adc_clock() {
  change_register_value(&RCC_APB2ENR, 0b1, ADC1EN);
}

static void enable_adc() {
  change_register_value(&ADC1_CR2, 0b01, ADON);
}

static void pick_channel(uint32_t channel) {
  change_register_value(&ADC1_SQR3, channel, 0);
}


static void potentiometer_init(uint32_t pin) {
  setup_gpio_mode(pin, 0b11);
}

static void start_conversion() {
  change_register_value(&ADC1_CR2, 0b01, SWSTART);
}

uint16_t read_adc() {
  start_conversion();
  while (((ADC1_SR >> EOC) & 1) != 1 ) {}
  return ADC1_DR;
}

void adc_init(uint32_t pin) {
 enable_adc_clock();
 enable_adc();
 potentiometer_init(pin);
 pick_channel(POT_CHANNEL);
}
