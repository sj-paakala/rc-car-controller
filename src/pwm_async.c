#include "pwm_async.h"
#include "gpio.h"
#include "timer.h"
#include "arithmetic.h"

#define PERIOD_TICKS 80000u

static uint32_t pwm_pin;
static uint32_t pwm_on;
static uint32_t pwm_off;
static uint32_t duty_ticks;
static uint32_t period_start;

void pwm_async_init(uint32_t pin, uint32_t active_low)
{
    pwm_pin = pin;
    pwm_on = active_low ? 0u : 1u;
    pwm_off = active_low ? 1u : 0u;

    duty_ticks = 0;
    period_start = timer_cycles();

    gpio_write(pwm_pin, pwm_off);
    gpio_set_output(pwm_pin);
}

void pwm_async_set(uint32_t duty)
{
    if (duty > 100u)
        duty = 100u;

    duty_ticks = umul32(duty, 800u);
}

void pwm_async_update(void)
{
    uint32_t now = timer_cycles();
    uint32_t elapsed = now - period_start;

    if (elapsed >= PERIOD_TICKS)
    {
        period_start = now;
        elapsed = 0;
    }

    if (elapsed < duty_ticks)
        gpio_write(pwm_pin, pwm_on);
    else
        gpio_write(pwm_pin, pwm_off);
}

void pwm_async_stop(void)
{
    duty_ticks = 0;
    gpio_write(pwm_pin, pwm_off);
}
