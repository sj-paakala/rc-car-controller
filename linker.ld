ENTRY(_start)

MEMORY
{
    iram (rx) : ORIGIN = 0x40100000, LENGTH = 32K
    dram (rw) : ORIGIN = 0x3FFE8000, LENGTH = 80K
}

SECTIONS
{
    .text :
    {
        . = ALIGN(4);

        KEEP(*(.entry.literal))
        KEEP(*(.entry))

        *(.literal*)
        *(.text*)

        . = ALIGN(4);
    } > iram

    .rodata :
    {
        *(.rodata*)
    } > dram

    .data :
    {
        *(.data*)
    } > dram

    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        _bss_start = .;

        *(.bss*)
        *(COMMON)

        . = ALIGN(4);
        _bss_end = .;
    } > dram

    _stack_top = ORIGIN(dram) + LENGTH(dram);
}

PROVIDE(ets_isr_attach = 0x40000F88);
PROVIDE(ets_isr_mask = 0x40000F98);
PROVIDE(ets_isr_unmask = 0x40000FA8);
