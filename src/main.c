#include <stdint.h>
#include "gpio.h"
#include "watchdog.h"
#include "uart.h"
#include "shell.h"

#define LED_PIN 2u
#define GPIO2_MUX (*(volatile uint32_t *)0x60000838u)

void main(void)
{
    watchdog_feed();
    uart_init();

    GPIO2_MUX &= ~(0x13u << 4);

    gpio_write(LED_PIN, 1);
    gpio_set_output(LED_PIN);

    uart_puts("\r\nNikko RC Controller v0.0.3\r\n");
    uart_puts("System initialized.\r\n");
    uart_puts("Type help for available commands.\r\n\r\n");

    shell_run();
}
