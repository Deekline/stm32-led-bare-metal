#include <stdint.h>
#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOA_MODER (*(volatile uint32_t *)0x40020000)

int main(void) {

RCC_AHB1ENR |= (1 << 0);
GPIOA_MODER &= ~(0b11 << 10);
GPIOA_MODER |= (0b01 << 10);
return 0;
}