#ifndef REGISTER_UTILS_H
#define REGISTER_UTILS_H
#include <stdint.h>

void mask_register(volatile uint32_t *reg, uint32_t value, uint32_t position);
void change_register_value(volatile uint32_t *reg, uint32_t value, uint32_t position);
void flip_register_value(volatile uint32_t *reg, uint32_t value, uint32_t position);

#endif
