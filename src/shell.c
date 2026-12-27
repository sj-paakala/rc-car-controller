#include <stdint.h>
#include "shell.h"
#include "uart.h"
#include "gpio.h"
#include "timer.h"
#include "hw_timer.h"
#include "pwm.h"
#include "pwm_irq.h"
#include "failsafe.h"
#include "watchdog.h"
#include "motor.h"
#include "convert.h"

#define BUFFER_SIZE 64u
#define LED_PIN 2u

static int str_equal(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (*a != *b)
            return 0;

        a++;
        b++;
    }

    return *a == *b;
}

static int starts_with(const char *str, const char *prefix)
{
    while (*prefix)
    {
        if (*str++ != *prefix++)
            return 0;
    }

    return 1;
}

static void execute(const char *cmd)
{
    if (str_equal(cmd, "help"))
    {
        uart_puts("Available commands:\r\n");
        uart_puts("  help\r\n");
        uart_puts("  info\r\n");
        uart_puts("  led on\r\n");
        uart_puts("  led off\r\n");
        uart_puts("  clear\r\n");
    }
    else if (str_equal(cmd, "info"))
    {
        uart_puts("Nikko RC Controller v0.0.3\r\n");
        uart_puts("CPU: Xtensa LX106\r\n");
        uart_puts("Flash: 4096 KB\r\n");
        uart_puts("Firmware: Bare metal\r\n");
    }
    else if (str_equal(cmd, "led on"))
    {
        gpio_write(LED_PIN, 0);
        uart_puts("LED ON\r\n");
    }
    else if (str_equal(cmd, "led off"))
    {
        gpio_write(LED_PIN, 1);
        uart_puts("LED OFF\r\n");
    }
    else if (str_equal(cmd, "blink"))
    {
    uart_puts("Blinking five times...\r\n");

    for (uint32_t i = 0; i < 5; i++)
    {
        gpio_write(LED_PIN, 0);
        timer_delay_ms(500);

        gpio_write(LED_PIN, 1);
        timer_delay_ms(500);
    }
    uart_puts("Done\r\n");
    }
    else if (str_equal(cmd, "ping"))
    {
    failsafe_refresh();
    uart_puts("pong\r\n");
    }

    else if (starts_with(cmd, "speed "))
{
    int32_t speed;

    if (parse_int(cmd + 6, &speed) &&
        speed >= -100 && speed <= 100)
    {
        motor_set_speed(speed);
        failsafe_refresh();

        uart_puts("Target speed: ");
        print_int(speed);
        uart_puts("%\r\n");
    }
    else
    {
        uart_puts("Invalid speed. Use -100 to 100.\r\n");
    }
}

    else if (str_equal(cmd, "stop"))
    {
        motor_stop();
        uart_puts("Stopped\r\n");
    }
    else if (str_equal(cmd, "clear"))
    {
        uart_puts("\033[2J\033[H");
    }
    else if (str_equal(cmd, "timer test"))
    {
    motor_stop();
    hw_timer_init();

    uart_puts("Testing hardware timer...\r\n");

    for (uint32_t i = 0; i < 10; i++)
    {
        if (hw_timer_read() > 2500000u)
            gpio_write(LED_PIN, 0);
        else
            gpio_write(LED_PIN, 1);

        timer_delay_ms(100);
    }

    hw_timer_stop();
    gpio_write(LED_PIN, 1);

    uart_puts("Timer test complete\r\n");
    }
else if (str_equal(cmd, "status"))
{
    uart_puts("Motor status\r\n");

    uart_puts("Current throttle: ");
    print_int(motor_get_speed());
    uart_puts("%\r\n");

    uart_puts("Target throttle:  ");
    print_int(motor_get_target());
    uart_puts("%\r\n");
}
    else if (*cmd)
    {
        uart_puts("Unknown command\r\n");
    }
}

void shell_run(void)
{
    char buffer[BUFFER_SIZE];
    uint32_t pos = 0;

    uart_puts("rc > ");

    while (1)
    {

	watchdog_feed();
	failsafe_update();
	motor_update();

	if (!uart_available())
    	continue;

	char c = uart_getc();

        if (c == '\r' || c == '\n')
        {
            buffer[pos] = '\0';

            uart_puts("\r\n");
            execute(buffer);

            pos = 0;
            uart_puts("rc > ");
        }
        else if (c == '\b' || c == 127)
        {
            if (pos > 0)
            {
                pos--;
                uart_puts("\b \b");
            }
        }
        else if (c >= 32 && c <= 126)
        {
            if (pos < BUFFER_SIZE - 1)
            {
                buffer[pos++] = c;
                uart_putc(c);
            }
        }
    }
}
