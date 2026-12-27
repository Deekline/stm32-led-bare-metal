#include "exti.h"
#include "../util/register_utils.h"
#include <stdint.h>

#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOB_MODER (* (volatile uint32_t *) 0x40020400)
#define RCC_APB2ENR (* (volatile uint32_t *) 0x40023844)
#define SYSCFG_EXTICR1 (* (volatile uint32_t *) 0x40013808)
#define EXTI_FTSR (* (volatile uint32_t *) 0x40013C0C)
#define EXTI_IMR (* (volatile uint32_t *) 0x40013C00)
#define EXTI_PR (* (volatile uint32_t *) 0x40013C14)
#define NVIC_ISER0 (* (volatile uint32_t *) 0xE000E100)

#define GPIOBEN_BIT 1
#define SYSCFG_BIT 14
#define GPIOB_PIN 0
#define EXTI0 0 // [3, 0]
#define NVIC_EXTI0 6

volatile uint8_t sensor_tick = 0;
volatile uint32_t sensor_count = 0; // debug: counts every falling edge, watch it in the debugger

static void enable_gpiob_clock() {
  change_register_value(&RCC_AHB1ENR,  1,GPIOBEN_BIT);
}

static void setup_gpiob_mode() {
  mask_register(&GPIOB_MODER, 0b11, GPIOB_PIN * 2);
  change_register_value(&GPIOB_MODER, 0b00, GPIOB_PIN * 2);
}

static void enable_syscfg_clock () {
  change_register_value(&RCC_APB2ENR, 0b1, SYSCFG_BIT);
}

static void route_exti0_to_gpiob () {
  mask_register(&SYSCFG_EXTICR1, 0b1111, EXTI0);
  change_register_value(&SYSCFG_EXTICR1, 0b001, EXTI0);
}

static void config_exti0 () {
  change_register_value(&EXTI_FTSR, 0b1, 0);
  change_register_value(&EXTI_IMR, 0b1, 0);
}

static void setup_nvic(void) {
    change_register_value(&NVIC_ISER0, 1, NVIC_EXTI0);
}

void EXTI0_IRQHandler(void) {
  EXTI_PR = 1;
  sensor_count++;
  sensor_tick = 1;
}

void setup_exti0() {
  enable_gpiob_clock();
  setup_gpiob_mode();
  enable_syscfg_clock();
  route_exti0_to_gpiob();
  config_exti0();
  setup_nvic();
}

