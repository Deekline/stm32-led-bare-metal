#ifndef CLOCK_H
#define CLOCK_H
#include <stdint.h>

void config_pll(uint32_t pllm_value, uint32_t plln_value, uint32_t pllp_value);
void enable_pll(void);
void select_pll(void);
void is_pll_applied(void);
void is_rcc_ready(void);
void setup_pll(uint32_t pllm_value, uint32_t plln_value, uint32_t pllp_value);

#endif