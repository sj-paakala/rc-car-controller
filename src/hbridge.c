#include "hbridge.h"
#include "gpio.h"
#include "pinmux.h"
#include "pwm_irq.h"
#include "critical.h"
#include "failsafe.h"

#define FORWARD_PIN 5u
#define REVERSE_PIN 4u

static int32_t direction;

void hbridge_init(void)
{
    pinmux_select_gpio(FORWARD_PIN);
    pinmux_select_gpio(REVERSE_PIN);

    gpio_write(FORWARD_PIN, 0);
    gpio_write(REVERSE_PIN, 0);

    gpio_set_output(FORWARD_PIN);
    gpio_set_output(REVERSE_PIN);

    pwm_irq_init(FORWARD_PIN, 0);

    direction = 0;
}

void hbridge_stop(void)
{
    pwm_irq_stop();

    gpio_write(FORWARD_PIN, 0);
    gpio_write(REVERSE_PIN, 0);

    direction = 0;
}

static void hbridge_apply(int32_t speed)
{
    if (speed > 100)
        speed = 100;

    if (speed < -100)
        speed = -100;

    if (speed == 0)
    {
        hbridge_stop();
        return;
    }

    int32_t new_direction = speed > 0 ? 1 : -1;

    uint32_t duty = speed > 0
        ? (uint32_t)speed
        : (uint32_t)(-speed);

    if (new_direction != direction)
    {
        hbridge_stop();

        uint32_t pin = new_direction > 0
            ? FORWARD_PIN
            : REVERSE_PIN;

        pwm_irq_init(pin, 0);

        direction = new_direction;
    }

    pwm_irq_set(duty);
}
void hbridge_set(int32_t speed)
{
    uint32_t ps = critical_enter();

    if (failsafe_is_tripped())
    {
        hbridge_stop();
    }
    else
    {
        hbridge_apply(speed);
    }

    critical_exit(ps);
}
