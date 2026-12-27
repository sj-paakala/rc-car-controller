#include "safety_timer.h"
#include "cpu_timer.h"
#include "interrupt.h"
#include "failsafe.h"

#define SAFETY_INTERRUPT 6u
#define SAFETY_MASK (1u << SAFETY_INTERRUPT)

#define INTERVAL_TICKS 800000u

static volatile uint32_t tick_count;

static void safety_isr(void *arg, void *frame)
{
    (void)arg;
    (void)frame;

    cpu_timer_compare_write(
        cpu_timer_read() + INTERVAL_TICKS
    );

    tick_count++;
    failsafe_check_isr();
}

void safety_timer_init(void)
{
    ets_isr_mask(SAFETY_MASK);

    tick_count = 0;

    ets_isr_attach(
        SAFETY_INTERRUPT,
        safety_isr,
        0
    );

    cpu_timer_compare_write(
        cpu_timer_read() + INTERVAL_TICKS
    );

    ets_isr_unmask(SAFETY_MASK);
}

uint32_t safety_timer_get_ticks(void)
{
    return tick_count;
}
