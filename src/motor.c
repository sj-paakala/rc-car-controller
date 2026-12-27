#include "motor.h"
#include "pwm_irq.h"
#include "timer.h"

#define UPDATE_TICKS 800000u
#define REVERSE_DELAY 20000000u

static int32_t current_speed;
static int32_t target_speed;
static int32_t last_direction;

static uint32_t last_update;
static uint32_t stopped_at;

void motor_init(void)
{
    current_speed = 0;
    target_speed = 0;
    last_direction = 0;

    last_update = timer_cycles();
    stopped_at = last_update;

    pwm_irq_stop();
}

void motor_set_speed(int32_t speed)
{
    if (speed > 100)
        speed = 100;

    if (speed < -100)
        speed = -100;

    target_speed = speed;
}

void motor_update(void)
{
    uint32_t now = timer_cycles();

    if (now - last_update < UPDATE_TICKS)
        return;

    last_update = now;

    if (current_speed == target_speed)
        return;

    if (current_speed == 0 && target_speed != 0)
    {
        int32_t direction =
            target_speed > 0 ? 1 : -1;

        if (last_direction != 0 &&
            direction != last_direction &&
            now - stopped_at < REVERSE_DELAY)
        {
            return;
        }
    }

    if (current_speed < target_speed)
        current_speed++;
    else
        current_speed--;

    if (current_speed == 0)
    {
        stopped_at = now;
        pwm_irq_stop();
        return;
    }

    last_direction = current_speed > 0 ? 1 : -1;

    uint32_t duty = current_speed < 0
        ? (uint32_t)(-current_speed)
        : (uint32_t)current_speed;

    pwm_irq_set(duty);
}

void motor_stop(void)
{
    if (current_speed != 0)
        stopped_at = timer_cycles();

    current_speed = 0;
    target_speed = 0;

    pwm_irq_stop();
}

int32_t motor_get_speed(void)
{
    return current_speed;
}

int32_t motor_get_target(void)
{
    return target_speed;
}
