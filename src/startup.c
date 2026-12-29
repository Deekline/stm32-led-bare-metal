/*
 * The "first instruction to run on power-up" setup, in plain C instead of
 * assembly. Two things happen automatically in hardware the moment the
 * chip powers on: it reads the first word in flash as the initial stack
 * pointer, and the second word as the address to jump to. That's what
 * `vector_table[]` below provides - nothing more is needed for this to
 * work.
 */
#include <stdint.h>

extern uint32_t _estack;
extern uint32_t _sidata, _edata, _sdata;
extern uint32_t _sbss, _ebss;

void Reset_Handler(void);
void Default_Handler(void);
void TIM2_IRQHandler(void);
void EXTI0_IRQHandler(void);
int main(void);

/* Only the entries we might actually hit are filled in; everything else
 * points at a handler that just stops, so an unexpected event is obvious
 * (stuck) rather than silently running garbage. Index 44 is TIM2's slot
 * (Position 28 in RM0390's NVIC table, +16 for the core exceptions). */
__attribute__((section(".isr_vector")))
void (*const vector_table[])(void) = {
    (void (*)(void))&_estack, /* 0: initial stack pointer */
    Reset_Handler,            /* 1: this runs first */
    Default_Handler,          /* 2: NMI */
    Default_Handler,          /* 3: HardFault */
    Default_Handler,          /* 4: MemManage */
    Default_Handler,          /* 5: BusFault */
    Default_Handler,          /* 6: UsageFault */
    Default_Handler,          /* 7: reserved */
    Default_Handler,          /* 8: reserved */
    Default_Handler,          /* 9: reserved */
    Default_Handler,          /* 10: reserved */
    Default_Handler,          /* 11: SVCall */
    Default_Handler,          /* 12: Debug Monitor */
    Default_Handler,          /* 13: reserved */
    Default_Handler,          /* 14: PendSV */
    Default_Handler,          /* 15: SysTick */
    Default_Handler,          /* 16: WWDG (IRQ0) */
    Default_Handler,          /* 17: PVD (IRQ1) */
    Default_Handler,          /* 18: TAMP_STAMP (IRQ2) */
    Default_Handler,          /* 19: RTC_WKUP (IRQ3) */
    Default_Handler,          /* 20: FLASH (IRQ4) */
    Default_Handler,          /* 21: RCC (IRQ5) */
    EXTI0_IRQHandler,          /* 22: EXTI0 (IRQ6) */
    Default_Handler,          /* 23: EXTI1 (IRQ7) */
    Default_Handler,          /* 24: EXTI2 (IRQ8) */
    Default_Handler,          /* 25: EXTI3 (IRQ9) */
    Default_Handler,          /* 26: EXTI4 (IRQ10) */
    Default_Handler,          /* 27: DMA1_Stream0 (IRQ11) */
    Default_Handler,          /* 28: DMA1_Stream1 (IRQ12) */
    Default_Handler,          /* 29: DMA1_Stream2 (IRQ13) */
    Default_Handler,          /* 30: DMA1_Stream3 (IRQ14) */
    Default_Handler,          /* 31: DMA1_Stream4 (IRQ15) */
    Default_Handler,          /* 32: DMA1_Stream5 (IRQ16) */
    Default_Handler,          /* 33: DMA1_Stream6 (IRQ17) */
    Default_Handler,          /* 34: ADC (IRQ18) */
    Default_Handler,          /* 35: CAN1_TX (IRQ19) */
    Default_Handler,          /* 36: CAN1_RX0 (IRQ20) */
    Default_Handler,          /* 37: CAN1_RX1 (IRQ21) */
    Default_Handler,          /* 38: CAN1_SCE (IRQ22) */
    Default_Handler,          /* 39: EXTI9_5 (IRQ23) */
    Default_Handler,          /* 40: TIM1_BRK_TIM9 (IRQ24) */
    Default_Handler,          /* 41: TIM1_UP_TIM10 (IRQ25) */
    Default_Handler,          /* 42: TIM1_TRG_COM_TIM11 (IRQ26) */
    Default_Handler,          /* 43: TIM1_CC (IRQ27) */
    TIM2_IRQHandler,          /* 44: TIM2 (IRQ28) */
};

void Default_Handler(void)
{
    while (1) {
    }
}

void Reset_Handler(void)
{
    /* Copy any initialized globals from flash into RAM. */
    const uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* Zero out uninitialized globals - RAM doesn't start at zero on its own. */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }

    main();

    /* main() should never return, but if it somehow does, stop here
     * rather than running off into nothing. */
    while (1) {
    }
}
