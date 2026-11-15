/*
 * Minimal newlib syscall stubs for a bare-metal (no OS) target. newlib's
 * default startup sequence calls exit(main()) -> _exit() even though we
 * never reach it (main() never returns) - the linker still needs _exit
 * to exist to produce a complete binary.
 *
 * _exit must never return: there is nothing valid to return to on a chip
 * with no OS underneath it.
 */
void _exit(int status)
{
    (void)status;
    while (1) {
    }
}
