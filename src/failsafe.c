#include "failsafe.h"
#include "timer.h"
#include "motor.h"
#include "pwm_irq.h"
#include "critical.h"

#define TIMEOUT_TICKS 240000000u

static volatile uint32_t last_contact;
static volatile uint32_t armed;
static volatile uint32_t tripped;

void failsafe_refresh(void)
{
    uint32_t ps = critical_enter();

    if (!tripped)
    {
        last_contact = timer_cycles();
        armed = 1;
    }

    critical_exit(ps);
}

uint32_t failsafe_is_tripped(void)
{
    return tripped;
}

void failsafe_check_isr(void)
{
    if (!armed || tripped)
        return;

    uint32_t elapsed =
        timer_cycles() - last_contact;

    if (elapsed >= TIMEOUT_TICKS)
    {
        tripped = 1;
        armed = 0;

        pwm_irq_emergency_stop();
    }
}

void failsafe_update(void)
{
    if (tripped)
        motor_stop();
}
