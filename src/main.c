#include <stdint.h>
#include "clock/clock.h"
#include "gpio/gpio.h"
#include "timer/timer.h"
#include "exti/exti.h"
#include "debounce/debounce.h"
#include "relay/relay.h"
#include "adc/adc.h"
#include "i2c/i2c.h"
#define GPIOB_IDR (* (volatile uint32_t *) 0x40020410)
#define FLASH_ACR (* (volatile uint32_t *)0x40023C00)

#define LED_PIN 5
#define RELAY_PIN1 8
#define RELAY_PIN2 9
#define POTENTIOMETER_PIN 0
#define PSC 44
#define ARR 999


static uint32_t fade_level = 0;      // current PWM duty cycle, 0..999
static int32_t fade_direction = 1;
static uint32_t since_last = 0;      // ms since relay 1 last toggled
static uint32_t sample_tick = 0;     // ms since relay 2 last sampled PB0
static uint32_t pot_tick = 0;
static uint16_t pot_value = 0; // for potentiometer debug
static bool oled_found = false;

static struct Debounce d;

void is_flash_acr_ready(void) {
    while ((FLASH_ACR & 0xF) != 1) {}
}

// LED fade: one duty-cycle step per 1 ms tick, bouncing between 0 and 999.
static void fade_step(void) {
    fade_level += fade_direction;
    set_duty_cycle(fade_level);
    if(fade_level >= 999) {
        fade_direction = -1;
    }
    if(fade_level == 0) {
        fade_direction = 1;
    }
}

// Relay 1: EXTI event + 200 ms lockout, toggles on each accepted event.
static void relay1_on_sensor_event(void) {
    since_last += 1;
    if (sensor_tick) {
        sensor_tick = 0;
        if(since_last >= 200) {
            relay_toggle(RELAY_PIN1);
            since_last = 0;
        }
    }
}

// Relay 2: sample PB0 every 10 ms, follow the debounced level.
static void relay2_sample(void) {
    sample_tick += 1;
    if(sample_tick >= 10) {
        sample_tick = 0;
        uint32_t new_reading = (GPIOB_IDR >> 0) & 1;
        if(debounce(&d, new_reading)) {
            relay_set(RELAY_PIN2, d.last_reading == 0);  // sensor LOW = something detected
        }
    }
}

static void read_potentiometer() {
  pot_tick += 1;
  if(pot_tick >= 100) {
    pot_tick = 0;
    pot_value = read_adc();
  }
}


int main(void) {
    FLASH_ACR = 1;
    is_flash_acr_ready();

    setup_pll(0b1000, 0b1011010, 0b01); // PLLM=8, PLLN=90, PLLP encoding=01 (=4) -> 45MHz

    enable_gpio();
    relay_init(RELAY_PIN1);
    relay_init(RELAY_PIN2);

    setup_gpio_mode(LED_PIN, 0b10);  // alternate function
    setup_gpio_af(LED_PIN, 1);        // AF1 -> TIM2_CH1

    setup_timer(PSC, ARR);
    setup_exti0();

    adc_init(POTENTIOMETER_PIN);
    i2c_init();
    oled_found = i2c_ping(0x3C);

    uint8_t cmds[] = {0x00, 0x8D, 0x14, 0xAF, 0xA5};
    i2c_write(0x3C, cmds, sizeof(cmds));

    d.last_reading = (GPIOB_IDR >> 0) & 1;
    d.stable_count = 0;

    while(1) {
        if(tim2_tick) {        // every 1 ms
            tim2_tick = 0;
            fade_step();
            relay1_on_sensor_event();
            relay2_sample();
            read_potentiometer();
        }
    }

    return 0;
}
