#include "register_utils.h"

void mask_register(volatile uint32_t *reg, uint32_t value, uint32_t position) {
    *reg &= ~(value << position);
}

void change_register_value(volatile uint32_t *reg, uint32_t value, uint32_t position) {
    *reg |= (value << position);
}

void flip_register_value(volatile uint32_t *reg, uint32_t value, uint32_t position) {
  *reg ^= (value << position);
}
