#ifndef TIMER_H
#define TIMER_H
#include <stdint.h>

extern volatile uint8_t tim2_tick;

void set_duty_cycle(uint32_t value);
void config_pwm(void);
void enable_timer_clock(void);
void config_timer(uint32_t psc_value, uint32_t arr_value);
void enable_timer_interrupt(void);
void start_timer(void);
void setup_timer(uint32_t psc_value, uint32_t arr_value);

#endif