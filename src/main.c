#include <stdint.h>
#define RCC_CR (*(volatile uint32_t *) 0x40023800)
#define RCC_PLLCFGR (* (volatile uint32_t *)0x40023804)
#define RCC_CFGR (*(volatile uint32_t *) 0x40023808)
#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOA_MODER (*(volatile uint32_t *)0x40020000)
#define GPIOA_ODR (* (volatile uint32_t *)0x40020014)
#define FLASH_ACR (* (volatile uint32_t *)0x40023C00)

#define LED_PIN 5
#define PLLON_BIT 24
#define PLLREADY_BIT 25
#define PLLM 0 // [5,0]
#define PLLN 6 // [14,6]
#define PLLP 16 // [17,16]


void delay (uint32_t count) {
    for (volatile uint32_t i = 0; i < count; i++) {
    }
}

void mask_register(volatile uint32_t *reg, uint32_t value, uint32_t position) {
    *reg &= ~(value << position);
}

void change_register_value(volatile uint32_t *reg, uint32_t value, uint32_t position) {
    *reg |= (value << position);
}

void enable_gpio(void) {
    change_register_value(&RCC_AHB1ENR, 1, 0);
}

void enable_pll(void) {
    mask_register(&RCC_CR, 0b01, PLLON_BIT);
    change_register_value(&RCC_CR, 0b01, PLLON_BIT);
}

void setup_pll(void) {
    mask_register(&RCC_PLLCFGR, 0b111111, PLLM);
    mask_register(&RCC_PLLCFGR, 0b111111111, PLLN);
    mask_register(&RCC_PLLCFGR, 0b11, PLLP);

    change_register_value(&RCC_PLLCFGR, 0b1000, PLLM);
    change_register_value(&RCC_PLLCFGR, 0b1011010, PLLN);
    change_register_value(&RCC_PLLCFGR, 0b01, PLLP);
}

void select_pll(void) {
    mask_register(&RCC_CFGR, 0b11, 0);
    change_register_value(&RCC_CFGR, 0b10, 0);
}

void setup_gpio(void) {
    mask_register(&GPIOA_MODER, 0b11, (LED_PIN *2));
    change_register_value(&GPIOA_MODER, 0b01, (LED_PIN * 2));
}

void is_rcc_ready(void){
    while(!(RCC_CR & (1 << PLLREADY_BIT))) {}
}

void is_flash_acr_ready(void) {
    while ((FLASH_ACR & 0xF) != 2) {}
}

void is_pll_applied(void) {
    while ((RCC_CFGR & (0b11 << 2)) != (0b10 << 2)) {}
}

int main(void) {
    FLASH_ACR = 2;

    is_flash_acr_ready();

    setup_pll();
    enable_pll();

    is_rcc_ready();
    select_pll();
    is_pll_applied();

    enable_gpio();

    setup_gpio();

    while(1) {
        uint32_t mask = 0b01 << LED_PIN;
        GPIOA_ODR ^= mask;
        delay(100000);
    }

    return 0;
}