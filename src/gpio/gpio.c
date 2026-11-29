#include "gpio.h"
#include "../util/register_utils.h"

#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOA_MODER (*(volatile uint32_t *)0x40020000)
#define GPIOA_AFRL (*(volatile uint32_t *)0x40020020)
#define GPIOA_AFRH (*(volatile uint32_t *)0x40020024)

void enable_gpio(void) {
    change_register_value(&RCC_AHB1ENR, 1, 0);
}

void setup_gpio_mode(uint32_t pin, uint32_t mode) {
    mask_register(&GPIOA_MODER, 0b11, (pin * 2));
    change_register_value(&GPIOA_MODER, mode, (pin * 2));
}

void setup_gpio_af(uint32_t pin, uint32_t af) {
    if(pin <= 7) {
        mask_register(&GPIOA_AFRL, 0b1111, (pin * 4));
        change_register_value(&GPIOA_AFRL, af, (pin * 4));
    }else {
        mask_register(&GPIOA_AFRH, 0b1111, ((pin - 8) * 4));
        change_register_value(&GPIOA_AFRH, af, ((pin - 8) * 4));
    }
}
