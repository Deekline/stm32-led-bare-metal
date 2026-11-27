#include "gpio.h"
#include "../util/register_utils.h"

#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOA_MODER (*(volatile uint32_t *)0x40020000)

void enable_gpio(void) {
    change_register_value(&RCC_AHB1ENR, 1, 0);
}

void setup_gpio(uint32_t pin) {
    mask_register(&GPIOA_MODER, 0b11, (pin * 2));
    change_register_value(&GPIOA_MODER, 0b01, (pin * 2));
}
