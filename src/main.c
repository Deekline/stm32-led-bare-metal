#include <stdint.h>
#include "clock/clock.h"
#include "gpio/gpio.h"
#include "timer/timer.h"
#include "exti/exti.h"
#include "util/register_utils.h"
#define GPIOA_ODR (* (volatile uint32_t *)0x40020014)
#define FLASH_ACR (* (volatile uint32_t *)0x40023C00)

#define LED_PIN 5
#define RELAY_PIN 8
#define PSC 44
#define ARR 999


void is_flash_acr_ready(void) {
    while ((FLASH_ACR & 0xF) != 1) {}
}


int main(void) {
    FLASH_ACR = 1;
    is_flash_acr_ready();

    setup_pll(0b1000, 0b1011010, 0b01); // PLLM=8, PLLN=90, PLLP encoding=01 (=4) -> 45MHz

    enable_gpio();
    // change RELAY_PIN ODR to 1 (relay off)
    change_register_value(&GPIOA_ODR,  0b01, RELAY_PIN);
    setup_gpio_mode(RELAY_PIN, 0b01);  // output

    setup_gpio_mode(LED_PIN, 0b10);  // alternate function
    setup_gpio_af(LED_PIN, 1);        // AF1 -> TIM2_CH1

    setup_timer(PSC, ARR);
    setup_exti0();

    volatile uint32_t tick = 0;
    int32_t direction = 1;
    uint32_t since_last = 0;

    while(1) {
        if(tim2_tick) {
            since_last += 1;
            if (sensor_tick) {
              sensor_tick = 0; tick = 0; direction = 1;
              if(since_last >= 200) {
                flip_register_value(&GPIOA_ODR, 1, RELAY_PIN);
                since_last = 0;
              }
            }
            tim2_tick = 0;
            tick += direction;
            set_duty_cycle(tick);
            if(tick >= 999) {
                direction = -1;
            }
            if(tick == 0) {
                direction = 1;
            }
        }
    }

    return 0;
}
