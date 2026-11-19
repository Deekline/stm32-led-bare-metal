#include <stdint.h>
#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOA_MODER (*(volatile uint32_t *)0x40020000)
#define GPIOA_ODR (* (volatile uint32_t *)0x40020014)
#define LED_PIN 5

void delay (uint32_t count) {
    for (volatile uint32_t i = 0; i < count; i++) {
    }
}
int main(void) {

    RCC_AHB1ENR |= (1 << 0);
    GPIOA_MODER &= ~(0b11 << (LED_PIN * 2));
    GPIOA_MODER |= (0b01 << (LED_PIN * 2));
    while(1) {
        uint32_t mask = 0b01 << LED_PIN;
        GPIOA_ODR ^= mask;
        delay(100000);
    }
return 0;
}