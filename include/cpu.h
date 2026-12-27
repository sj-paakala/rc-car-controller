#ifndef CPU_H
#define CPU_H

#include <stdint.h>

static inline uint32_t cpu_read_ps(void)
{
    uint32_t value;
    __asm__ volatile ("rsr %0, ps" : "=a"(value));
    return value;
}

static inline uint32_t cpu_read_intenable(void)
{
    uint32_t value;
    __asm__ volatile ("rsr %0, intenable" : "=a"(value));
    return value;
}

static inline uint32_t cpu_read_interrupt(void)
{
    uint32_t value;
    __asm__ volatile ("rsr %0, interrupt" : "=a"(value));
    return value;
}

#endif
