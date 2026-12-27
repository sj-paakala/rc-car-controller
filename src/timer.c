#include "timer.h"
#include "watchdog.h"

#define CPU_MHZ 80u

uint32_t timer_cycles(void)
{
    uint32_t cycles;

    __asm__ volatile ("rsr %0, ccount" : "=a"(cycles));

    return cycles;
}

void timer_delay_us(uint32_t us)
{
    uint32_t start = timer_cycles();
    uint32_t ticks = us * CPU_MHZ;

    while ((uint32_t)(timer_cycles() - start) < ticks)
    {
        watchdog_feed();
    }
}

void timer_delay_ms(uint32_t ms)
{
    while (ms--)
    {
        timer_delay_us(1000u);
    }
}
