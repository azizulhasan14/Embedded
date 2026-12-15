/* Linker script for STM32F446RETx (512KB Flash, 128KB RAM) */
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
    RAM (xrw)   : ORIGIN = 0x20000000, LENGTH = 128K
}

/* Stack/Heap sizes */
_stack_size = 0x2000;
_heap_size  = 0x1000;

PROVIDE(_estack = ORIGIN(RAM) + LENGTH(RAM));
PROVIDE(_sidata = LOADADDR(.data));
PROVIDE(_sdata = ADDR(.data));
PROVIDE(_edata = ADDR(.data) + SIZEOF(.data));
PROVIDE(_sbss = ADDR(.bss));
PROVIDE(_ebss = ADDR(.bss) + SIZEOF(.bss));

ENTRY(Reset_Handler)

SECTIONS
{
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } >FLASH

    .text :
    {
        . = ALIGN(4);
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } >FLASH

    .ARM.extab : { *(.ARM.extab*) } >FLASH
    .ARM.exidx : { *(.ARM.exidx*) } >FLASH

    .preinit_array : { *(.preinit_array) } >FLASH
    .init_array : { *(.init_array) } >FLASH
    .fini_array : { *(.fini_array) } >FLASH

    . = ALIGN(4);
    _etext = .;

    .data : AT (_etext)
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } >RAM

    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } >RAM

    ._user_heap_stack :
    {
        . = ALIGN(8);
        . = . + _heap_size;
        . = . + _stack_size;
        . = ALIGN(8);
    } >RAM

    . = ALIGN(8);
    _end = .;

    /DISCARD/ : { *(.note.GNU-stack) *(.gnu_debuglink) *(.gnu.lto_*) }
}