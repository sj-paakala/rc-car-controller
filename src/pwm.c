#include "pwm.h"
#include "gpio.h"
#include "timer.h"
#include "watchdog.h"
#include "arithmetic.h"

void pwm_run(uint32_t pin,
             uint32_t duty,
             uint32_t frequency,
             uint32_t duration_ms,
             uint32_t active_low)
{
    if (duty > 100u || frequency == 0u ||
        frequency > 1000000u)
        return;

    uint32_t period = udiv32(1000000u, frequency);
    uint32_t on_time = udiv32(umul32(period, duty), 100u);
    uint32_t off_time = period - on_time;

    uint32_t cycles =
        udiv32(umul32(duration_ms, frequency), 1000u);

    uint32_t on = active_low ? 0u : 1u;
    uint32_t off = active_low ? 1u : 0u;

    for (uint32_t i = 0; i < cycles; i++)
    {
        if (on_time)
        {
            gpio_write(pin, on);
            timer_delay_us(on_time);
        }

        if (off_time)
        {
            gpio_write(pin, off);
            timer_delay_us(off_time);
        }

        watchdog_feed();
    }

    gpio_write(pin, off);
}
