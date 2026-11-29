#include "../util/register_utils.h"
#define NVIC_ISER0 (* (volatile uint32_t *)0xE000E100)
#define RCC_APB1ENR (* (volatile uint32_t *)0x40023840)
#define TIM2_CR1 (* (volatile uint32_t *)0x40000000)
#define TIM2_CCR1 (* (volatile uint32_t *)0x40000034)
#define TIM2_DIER (* (volatile uint32_t *)0x4000000C)
#define TIM2_SR (* (volatile uint32_t *)0x40000010)
#define TIM2_PSC (* (volatile uint32_t *)0x40000028)
#define TIM2_ARR (* (volatile uint32_t *)0x4000002C)
#define TIM2_CCMR1 (* (volatile uint32_t *)0x40000018)
#define TIM2_CCER (* (volatile uint32_t *)0x40000020)

#define TIM2_NVIC_BIT 28
#define TIM2EN_BIT 0
#define CEN_BIT 0
#define UIE_BIT 0
#define UIF_BIT 0
#define CC1S 0 // [0, 1]
#define OC1M 4 // [6, 4]
#define CC1E_BIT 0

volatile uint8_t tim2_tick = 0;

void set_duty_cycle(uint32_t value) {
    TIM2_CCR1 = value;
}

void config_pwm(void) {
    mask_register(&TIM2_CCMR1, 0b11, CC1S);

    mask_register(&TIM2_CCMR1, 0b111, OC1M);
    change_register_value(&TIM2_CCMR1, 0b110, OC1M);

    change_register_value(&TIM2_CCER, 1, CC1E_BIT);
}

void TIM2_IRQHandler(void) {
    mask_register(&TIM2_SR, 0b01, UIF_BIT);
    tim2_tick = 1;
}

void enable_timer_clock(void) {
    change_register_value(&RCC_APB1ENR, 1, TIM2EN_BIT);
}

void config_timer(uint32_t psc_value, uint32_t arr_value) {
    TIM2_PSC = psc_value;
    TIM2_ARR = arr_value;
}

void enable_timer_interrupt(void) {
    change_register_value(&TIM2_DIER, 1, UIE_BIT);
    change_register_value(&NVIC_ISER0, 1, TIM2_NVIC_BIT);
}

void start_timer(void){
    change_register_value(&TIM2_CR1, 1, CEN_BIT);
}

void setup_timer(uint32_t psc_value, uint32_t arr_value){
    enable_timer_clock();
    config_timer(psc_value, arr_value);
    enable_timer_interrupt();
    config_pwm();
    start_timer();
}