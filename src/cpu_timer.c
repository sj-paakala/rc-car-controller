#include "cpu_timer.h"

uint32_t cpu_timer_read(void)
{
    uint32_t value;

    __asm__ volatile (
        "rsr %0, ccount" : "=a"(value)
    );

    return value;
}

uint32_t cpu_timer_compare_read(void)
{
    uint32_t value;

    __asm__ volatile (
        "rsr %0, ccompare0" : "=a"(value)
    );

    return value;
}

void cpu_timer_compare_write(uint32_t value)
{
    __asm__ volatile (
        "wsr %0, ccompare0\n"
        "rsync"
        :
        : "a"(value)
        : "memory"
    );
}
