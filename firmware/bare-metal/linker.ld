ENTRY(Reset_Handler)

MEMORY{
    FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 512K
    RAM (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

SECTIONS{
    .vector : { *(.vector) } > FLASH
    .text : { *(.text*) } > FLASH

    .rodata : { 
        *(.rodata*) 
        . = ALIGN(4);
    } > FLASH

/* NOTE: ld places next section at exactly where previous section ended. padding can move content but not section starting because when it arrived at placing section it already had where to place (already decided when previous section ended) */

    .data : {
        . = ALIGN(4);
        _sdata = .;          /* VMA start in RAM, for the copy loop */
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH       /* VMA in RAM, LMA in FLASH */

    _sidata = LOADADDR(.data);   /* LMA start in FLASH: the copy's source */

    .bss (NOLOAD) : {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    _estack = ORIGIN(RAM) + LENGTH(RAM);
}