#ifndef RELAY_H
#define RELAY_H
#include <stdint.h>
#include <stdbool.h>

// Relay module inputs are active LOW (PC817 optocoupler):
// pin LOW = relay on, pin HIGH = relay off. GPIOA pins only for now.

void relay_init(uint32_t pin);          // safe OFF first, then output mode
void relay_set(uint32_t pin, bool on);
void relay_toggle(uint32_t pin);

#endif
