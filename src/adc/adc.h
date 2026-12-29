#ifndef ADC_H
#define ADC_H
#include <stdint.h>

void adc_init(uint32_t pin);
uint16_t read_adc();
#endif
