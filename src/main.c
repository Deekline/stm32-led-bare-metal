/*
 * T1 placeholder. This proves the ARM cross-compiler + CMake wiring work -
 * that's T1's actual goal, not a bootable image. There is deliberately no
 * vector table, no reset handler, and no linker script yet: those are
 * T3 (register-level blink) and T4 (custom startup + linker script), not
 * pre-built here.
 */
int main(void)
{
    while (1) {
    }
    return 0;
}
