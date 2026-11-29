#ifndef GPIO_H
#define GPIO_H
#include <stdint.h>

void enable_gpio(void);
void setup_gpio_mode(uint32_t pin, uint32_t mode);
void setup_gpio_af(uint32_t pin, uint32_t af);

#endif
