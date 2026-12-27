#ifndef CRITICAL_H
#define CRITICAL_H

#include <stdint.h>

static inline uint32_t critical_enter(void)
{
    uint32_t ps;

    __asm__ volatile (
        "rsil %0, 15"
        : "=a"(ps)
        :
        : "memory"
    );

    return ps;
}

static inline void critical_exit(uint32_t ps)
{
    __asm__ volatile (
        "wsr %0, ps\n"
        "rsync"
        :
        : "a"(ps)
        : "memory"
    );
}

#endif
