#ifndef EXTI_H
#define EXTI_H
#include <stdint.h>

extern volatile uint8_t sensor_tick;

void setup_exti0(void);

#endif
