#ifndef DEBOUNCE_H
#define DEBOUNCE_H
#include <stdint.h>
#include <stdbool.h>

struct Debounce {
  uint32_t last_reading;
  uint32_t stable_count;
};

bool debounce(struct Debounce *d, uint32_t new_reading);

#endif
