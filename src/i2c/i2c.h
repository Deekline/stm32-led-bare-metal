#ifndef I2C_H
#define I2C_H
#include <stdint.h>
#include <stdbool.h>

void i2c_init();
bool i2c_ping(uint8_t address);

#endif
