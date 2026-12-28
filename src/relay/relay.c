#include "relay.h"
#include "../gpio/gpio.h"
#include "../util/register_utils.h"

#define GPIOA_ODR (* (volatile uint32_t *)0x40020014)

void relay_init(uint32_t pin) {
  // ODR resets to 0 = relay ON, so write OFF (1) before the pin becomes an output
  change_register_value(&GPIOA_ODR, 1, pin);
  setup_gpio_mode(pin, 0b01);  // output
}

void relay_set(uint32_t pin, bool on) {
  if (on) {
    mask_register(&GPIOA_ODR, 1, pin);          // LOW = on
  } else {
    change_register_value(&GPIOA_ODR, 1, pin);  // HIGH = off
  }
}

void relay_toggle(uint32_t pin) {
  flip_register_value(&GPIOA_ODR, 1, pin);
}
