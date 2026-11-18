#include <stdint.h>
#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)

int main(void) {

RCC_AHB1ENR |= (1 << 0);
return 0;
}