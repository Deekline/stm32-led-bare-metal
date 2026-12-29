#include "i2c.h"
#include "../util/register_utils.h"
#include "rcc.h"
#include <stdint.h>

#define GPIOB_MODER (* (volatile uint32_t *) 0x40020400)
#define GPIOB_OTYPER (* (volatile uint32_t *) 0x40020404)
#define GPIOB_AFRH (* (volatile uint32_t *) 0x40020424)

#define I2C1_CR2 (* (volatile uint32_t *) 0x40005404)
#define I2C1_CCR (* (volatile uint32_t *) 0x4000541C)
#define I2C1_TRISE (* (volatile uint32_t *) 0x40005420)
#define I2C1_CR1 (* (volatile uint32_t *) 0x40005400)

#define GPIOBEN_BIT 1
#define GPIOB_SCL 8
#define GPIOB_SDA 9

#define PE 0
#define I2C1EN 21
#define I2C_FREQ 0 // [5,0]
#define I2C_CCR 0 // [11,0]
#define TRISE 0  // [5,0]

static void enable_i2c_clock() {
 change_register_value(&RCC_APB1ENR, 0b01, I2C1EN);
}

static void enable_i2c() {
  mask_register(&I2C1_CR1, 0b1, PE);
  change_register_value(&I2C1_CR1, 0b01, PE);
}

static void set_i2c_clock_speed() {
    mask_register(&I2C1_CR2, 0b111111, I2C_FREQ);
    change_register_value(&I2C1_CR2, 0b101101, I2C_FREQ);
}

static void set_ccr_speed() {
    mask_register(&I2C1_CCR, 0xFFF, I2C_CCR);
    change_register_value(&I2C1_CCR, 225, I2C_CCR);
}

static void set_rise_time() {
    mask_register(&I2C1_TRISE, 0b111111, TRISE);
    change_register_value(&I2C1_TRISE, 46, TRISE);
}

static void enable_gpiob_clock() {
  change_register_value(&RCC_AHB1ENR, 1, GPIOBEN_BIT);
}

static void setup_open_drain() {
  change_register_value(&GPIOB_OTYPER, 0b01, GPIOB_SDA);
  change_register_value(&GPIOB_OTYPER, 0b01, GPIOB_SCL);
}

static void setup_gpiob_mode(uint32_t pin, uint32_t mode) {
    mask_register(&GPIOB_MODER, 0b11, (pin * 2));
    change_register_value(&GPIOB_MODER, mode, (pin * 2));
}

static void setup_gpiob_afrh(uint32_t pin, uint32_t af) {
  mask_register(&GPIOB_AFRH, 0b1111, ((pin - 8) * 4));
  change_register_value(&GPIOB_AFRH, af, ((pin - 8) * 4));
}

static void set_i2c_af() {
  setup_gpiob_afrh(GPIOB_SCL, 0b0100);
  setup_gpiob_afrh(GPIOB_SDA, 0b0100);
}

static void set_af_mode(){
setup_gpiob_mode(GPIOB_SCL, 0b10);
setup_gpiob_mode(GPIOB_SDA, 0b10);
}

void i2c_init() {
  enable_gpiob_clock();
  setup_open_drain();  // open-drain and AF first,
  set_i2c_af();
  set_af_mode();       // MODER last: pin joins the bus already open-drain
                       //
  enable_i2c_clock();
  set_i2c_clock_speed();
  set_ccr_speed();
  set_rise_time();
  enable_i2c();
}
