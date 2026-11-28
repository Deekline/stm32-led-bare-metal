#include <stdint.h>
#include "clock/clock.h"
#include "gpio/gpio.h"
#include "timer/timer.h"
#define GPIOA_ODR (* (volatile uint32_t *)0x40020014)
#define FLASH_ACR (* (volatile uint32_t *)0x40023C00)

#define LED_PIN 5
#define PSC 44999
#define ARR 499


void delay (uint32_t count) {
    for (volatile uint32_t i = 0; i < count; i++) {
    }
}


void is_flash_acr_ready(void) {
    while ((FLASH_ACR & 0xF) != 1) {}
}


int main(void) {
    FLASH_ACR = 1;
    is_flash_acr_ready();

    setup_pll(0b1000, 0b1011010, 0b01); // PLLM=8, PLLN=90, PLLP encoding=01 (=4) -> 45MHz

    enable_gpio();
    setup_gpio(LED_PIN);

    setup_timer(PSC, ARR);

    while(1) {
        if(tim2_tick) {
            uint32_t mask = 0b01 << LED_PIN;
            GPIOA_ODR ^= mask;
            tim2_tick = 0;
        }
    }

    return 0;
}
