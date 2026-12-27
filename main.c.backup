#include <stdint.h>
#include "gpio.h"
#include "watchdog.h"
#include "uart.h"
#include "shell.h"
#include "pwm_irq.h"
#include "motor.h"

#define LED_PIN 2u
#define GPIO2_MUX (*(volatile uint32_t *)0x60000838u)

void main(void)
{
    watchdog_feed();
    uart_init();

    GPIO2_MUX &= ~(0x13u << 4);

    pwm_irq_init(LED_PIN, 1);
    motor_init();

    uart_puts("\r\nNikko RC Controller v0.0.5\r\n");
    uart_puts("Interrupt-driven PWM\r\n");
    uart_puts("Type help for available commands.\r\n\r\n");

    shell_run();
}
