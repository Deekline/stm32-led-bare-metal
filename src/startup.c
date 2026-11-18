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
int main(void);

/* Only the entries we might actually hit are filled in; everything else
 * points at a handler that just stops, so an unexpected event is obvious
 * (stuck) rather than silently running garbage. */
__attribute__((section(".isr_vector")))
void (*const vector_table[])(void) = {
    (void (*)(void))&_estack, /* initial stack pointer */
    Reset_Handler,            /* this runs first */
    Default_Handler,          /* NMI */
    Default_Handler,          /* HardFault */
};

void Default_Handler(void)
{
    while (1) {
    }
}

void Reset_Handler(void)
{
    /* Copy any initialized globals from flash into RAM. */
    uint32_t *src = &_sidata;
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
