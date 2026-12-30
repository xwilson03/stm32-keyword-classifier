ENTRY (reset_handler)

MEMORY {
    FLASH (rx): ORIGIN = 0x08000000, LENGTH = 512K
    SRAM (rwx): ORIGIN = 0x20000000, LENGTH = 128K
}

SECTIONS {

    .isr_vector: {
        KEEP(*(.isr_vector))
    } >FLASH

    .text: {
        . = ALIGN(4);
        _text_start = .;

        *(.text)
        *(.rodata)

        . = ALIGN(4);
        _text_end = .;
    } >FLASH

    .data: {
        . = ALIGN(4);
        _data_start = .;

        *(.data)

        . = ALIGN(4);
        _data_end = .;
    } >SRAM AT> FLASH

    .bss: {
        . = ALIGN(4);
        _bss_start = .;

        *(.bss)

        . = ALIGN(4);
        _bss_end = .;
    } >SRAM
}
