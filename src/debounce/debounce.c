#include "debounce.h"

bool debounce(struct Debounce *d, uint32_t new_reading) {
      if(new_reading == d->last_reading) {
        d->stable_count += 1;
      }
      if(new_reading != d -> last_reading) {
        d->stable_count = 0;
        d->last_reading = new_reading;
      }
      return d->stable_count == 5;
}
