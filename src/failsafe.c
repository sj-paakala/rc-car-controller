#include <stdint.h>
#include "failsafe.h"
#include "timer.h"
#include "motor.h"

#define TIMEOUT_TICKS 240000000u

static uint32_t last_contact;
static uint32_t armed;

void failsafe_refresh(void)
{
    last_contact = timer_cycles();
    armed = 1;
}

void failsafe_update(void)
{
    if (!armed)
        return;

    uint32_t elapsed = timer_cycles() - last_contact;

    if (elapsed >= TIMEOUT_TICKS)
    {
        motor_stop();
        armed = 0;
    }
}
