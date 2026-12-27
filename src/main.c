#include <stdint.h>
#include "gpio.h"
#include "watchdog.h"

#define LED_PIN 2u

#define GPIO2_MUX (*(volatile uint32_t *)0x60000838u)

static void delay(void)
{
    for (volatile uint32_t i = 0; i < 1000000u; i++)
    {
        if ((i & 0xFFFu) == 0)
            watchdog_feed();
    }
}

void main(void)
{
    watchdog_feed();

    GPIO2_MUX &= ~(0x13u << 4);

    gpio_write(LED_PIN, 1);
    gpio_set_output(LED_PIN);

    while (1)
    {
        gpio_write(LED_PIN, 0);
        delay();

        gpio_write(LED_PIN, 1);
        delay();
    }
}
