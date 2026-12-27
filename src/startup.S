.section .entry, "ax"
.align 4

.global _start
.type _start, @function

_start:
    l32r a1, stack_address

    l32r a2, bss_start_address
    l32r a3, bss_end_address
    movi a4, 0

clear_bss:
    bgeu a2, a3, call_main
    s32i a4, a2, 0
    addi a2, a2, 4
    j clear_bss

call_main:
    call0 main

halt:
    j halt

.literal_position

.literal stack_address, _stack_top
.literal bss_start_address, _bss_start
.literal bss_end_address, _bss_end
