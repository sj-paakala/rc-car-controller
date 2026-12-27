#include "failsafe.h"
#include "timer.h"
#include "motor.h"
#include "pwm_irq.h"
#include "critical.h"

#define TIMEOUT_TICKS 1200000000u

static volatile safety_state_t state =
    SAFETY_DISARMED;

static volatile uint32_t last_contact;

safety_state_t failsafe_get_state(void)
{
    return state;
}

uint32_t failsafe_is_tripped(void)
{
    return state == SAFETY_FAULT;
}

uint32_t failsafe_is_armed(void)
{
    return state == SAFETY_ARMED;
}

int failsafe_arm(void)
{
    uint32_t ps = critical_enter();

    if (state != SAFETY_DISARMED ||
        motor_get_speed() != 0 ||
        motor_get_target() != 0)
    {
        critical_exit(ps);
        return 0;
    }

    last_contact = timer_cycles();
    state = SAFETY_ARMED;

    critical_exit(ps);

    return 1;
}

void failsafe_disarm(void)
{
    uint32_t ps = critical_enter();

    if (state != SAFETY_FAULT)
        state = SAFETY_DISARMED;

    motor_stop();

    critical_exit(ps);
}

int failsafe_reset(void)
{
    uint32_t ps = critical_enter();

    if (state != SAFETY_FAULT)
    {
        critical_exit(ps);
        return 0;
    }

    motor_stop();
    state = SAFETY_DISARMED;

    critical_exit(ps);

    return 1;
}

void failsafe_refresh(void)
{
    uint32_t ps = critical_enter();

    if (state == SAFETY_ARMED)
        last_contact = timer_cycles();

    critical_exit(ps);
}

void failsafe_check_isr(void)
{
    if (state != SAFETY_ARMED)
        return;

    uint32_t elapsed =
        timer_cycles() - last_contact;

    if (elapsed >= TIMEOUT_TICKS)
    {
        state = SAFETY_FAULT;
        pwm_irq_emergency_stop();
    }
}

void failsafe_update(void)
{
    if (state != SAFETY_ARMED)
    {
        if (motor_get_speed() != 0 ||
            motor_get_target() != 0)
        {
            motor_stop();
        }
    }
}
