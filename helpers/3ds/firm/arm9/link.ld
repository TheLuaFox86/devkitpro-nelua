OUTPUT_FORMAT("elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(_start)

MEMORY
{
    FIRM_RAM (rwx) : ORIGIN = 0x08006800, LENGTH = 0x00079800
}

PHDRS
{
    payload PT_LOAD FLAGS(7);
}

SECTIONS
{
    . = ORIGIN(FIRM_RAM);

    .text :
    {
        KEEP(*(.text.start))
        *(.text .text.*)
    } > FIRM_RAM :payload

    .rodata :
    {
        *(.rodata .rodata.*)
        *(.ARM.extab* .ARM.exidx*)
    } > FIRM_RAM :payload

    .data :
    {
        *(.data .data.*)
        *(.got .got.*)
    } > FIRM_RAM :payload

    .bss (NOLOAD) :
    {
        __bss_start = .;
        *(.bss .bss.*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end = .;
    } > FIRM_RAM :payload

    /DISCARD/ :
    {
        *(.comment .note .eh_frame .ARM.attributes)
    }
}
