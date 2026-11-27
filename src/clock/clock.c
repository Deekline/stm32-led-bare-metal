#include "clock.h"
#include "../util/register_utils.h"

#define PLLM 0 // [5,0]
#define PLLN 6 // [14,6]
#define PLLP 16 // [17,16]
#define PLLON_BIT 24
#define PLLREADY_BIT 25

#define RCC_CR (*(volatile uint32_t *) 0x40023800)
#define RCC_PLLCFGR (* (volatile uint32_t *)0x40023804)
#define RCC_CFGR (*(volatile uint32_t *) 0x40023808)

void config_pll(uint32_t pllm_value, uint32_t plln_value, uint32_t pllp_value) {
    mask_register(&RCC_PLLCFGR, 0b111111, PLLM);
    mask_register(&RCC_PLLCFGR, 0b111111111, PLLN);
    mask_register(&RCC_PLLCFGR, 0b11, PLLP);

    change_register_value(&RCC_PLLCFGR, pllm_value, PLLM);
    change_register_value(&RCC_PLLCFGR, plln_value, PLLN);
    change_register_value(&RCC_PLLCFGR, pllp_value, PLLP);
}

void enable_pll(void) {
    mask_register(&RCC_CR, 0b01, PLLON_BIT);
    change_register_value(&RCC_CR, 0b01, PLLON_BIT);
}

void select_pll(void) {
    mask_register(&RCC_CFGR, 0b11, 0);
    change_register_value(&RCC_CFGR, 0b10, 0);
}


void is_rcc_ready(void){
    while(!(RCC_CR & (1 << PLLREADY_BIT))) {}
}

void is_pll_applied(void) {
    while ((RCC_CFGR & (0b11 << 2)) != (0b10 << 2)) {}
}

void setup_pll(uint32_t pllm_value, uint32_t plln_value, uint32_t pllp_value) {
    config_pll(pllm_value, plln_value, pllp_value);
    enable_pll();
    is_rcc_ready();
    select_pll();
    is_pll_applied();
}