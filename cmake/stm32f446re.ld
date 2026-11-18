/*
 * Tells the linker where this specific chip's memory actually lives.
 * STM32F446RE: 512K flash starting at 0x08000000, 128K RAM at 0x20000000
 * (these numbers come straight from the datasheet).
 */
MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

/* Top of RAM - where the stack starts and grows downward from. */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
  /* Must be the very first thing in flash - the chip reads this on power-up. */
  .isr_vector :
  {
    KEEP(*(.isr_vector))
  } > FLASH

  .text :
  {
    *(.text*)
    *(.rodata*)
  } > FLASH

  _sidata = LOADADDR(.data);

  .data :
  {
    _sdata = .;
    *(.data*)
    _edata = .;
  } > RAM AT > FLASH

  .bss :
  {
    _sbss = .;
    *(.bss*)
    *(COMMON)
    _ebss = .;
  } > RAM
}
