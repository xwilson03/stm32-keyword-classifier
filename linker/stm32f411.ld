ENTRY (handle_reset)

MEMORY {
    FLASH (rx): ORIGIN = 0x08000000, LENGTH = 512K
    SRAM (rwx): ORIGIN = 0x20000000, LENGTH = 128K
}

_stack_start = ORIGIN(SRAM);
_stack_end   = _stack_start + LENGTH(SRAM);

SECTIONS {

    .ivt : {
        KEEP(*(.ivt*))
    } >FLASH

    .text : {
        . = ALIGN(4);
        _text_start = .;

        *(.text*)
        *(.rodata*)

        . = ALIGN(4);
        _text_end = .;
    } >FLASH

    .init_array : {
        . = ALIGN(4);
        _init_array_start = .;

        KEEP(*(.init_array*))

        . = ALIGN(4);
        _init_array_end = .;
    } >FLASH

    .data : {
        . = ALIGN(4);
        _data_start = .;
        _data_load = LOADADDR(.data);

        *(.data*)

        . = ALIGN(4);
        _data_end = .;
    } >SRAM AT> FLASH

    .bss : {
        . = ALIGN(4);
        _bss_start = .;

        *(.bss*)

        . = ALIGN(4);
        _bss_end = .;
    } >SRAM
}
