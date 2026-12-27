#include <stdint.h>
#include "shell.h"
#include "uart.h"
#include "watchdog.h"
#include "motor.h"
#include "failsafe.h"
#include "convert.h"
#include "safety_timer.h"

#define BUFFER_SIZE 64u

static int str_equal(const char *a, const char *b)
{
    while (*a && *a == *b)
    {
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
        uart_puts("  help       Show commands\r\n");
        uart_puts("  info       System information\r\n");
        uart_puts("  speed N    Set throttle (-100 to 100)\r\n");
        uart_puts("  status     Motor status\r\n");
        uart_puts("  stop       Immediate stop\r\n");
        uart_puts("  ping       Refresh failsafe\r\n");
        uart_puts("  clear      Clear terminal\r\n");
    }
    else if (str_equal(cmd, "info"))
    {
        uart_puts("Nikko RC Controller v0.0.7\r\n");
        uart_puts("CPU: Xtensa LX106\r\n");
        uart_puts("MCU: ESP8266EX\r\n");
        uart_puts("Firmware: Bare-metal C\r\n");
    }
    else if (starts_with(cmd, "speed "))
{
    int32_t speed;

    if (!failsafe_is_armed())
    {
        uart_puts("Controller not armed\r\n");
        return;
    }

    if (!parse_int(cmd + 6, &speed) ||
        speed < -100 || speed > 100)
    {
        uart_puts("Invalid speed\r\n");
        return;
    }

    motor_set_speed(speed);
    failsafe_refresh();

    uart_puts("Target speed: ");
    print_int(speed);
    uart_puts("%\r\n");
}
    else if (str_equal(cmd, "status"))
    {
        uart_puts("Current speed: ");
        print_int(motor_get_speed());
        uart_puts("%\r\n");

        uart_puts("Target speed:  ");
        print_int(motor_get_target());
        uart_puts("%\r\n");

	uart_puts("Safety state: ");

switch (failsafe_get_state())
{
    case SAFETY_DISARMED:
        uart_puts("DISARMED\r\n");
        break;

    case SAFETY_ARMED:
        uart_puts("ARMED\r\n");
        break;

    case SAFETY_FAULT:
        uart_puts("FAULT\r\n");
        break;
}
    }
    else if (str_equal(cmd, "stop"))
    {
        motor_stop();
        uart_puts("Motor stopped\r\n");
    }
    else if (str_equal(cmd, "ping"))
    {
        failsafe_refresh();
        uart_puts("pong\r\n");
    }
    else if (str_equal(cmd, "freeze"))
{
    uart_puts("Simulating application freeze\r\n");

    while (1)
    {
        watchdog_feed();
    }
}
else if (str_equal(cmd, "ticks"))
{
    uart_puts("Safety timer ticks: ");
    print_uint(safety_timer_get_ticks());
    uart_puts("\r\n");
}
else if (str_equal(cmd, "arm"))
{
    if (failsafe_arm())
        uart_puts("Controller armed\r\n");
    else
        uart_puts("Cannot arm controller\r\n");
}
else if (str_equal(cmd, "disarm"))
{
    failsafe_disarm();
    uart_puts("Motor disabled\r\n");
}
else if (str_equal(cmd, "resetfault"))
{
    if (failsafe_reset())
        uart_puts("Fault cleared. Disarmed.\r\n");
    else
        uart_puts("No fault to clear\r\n");
}
    else if (str_equal(cmd, "clear"))
    {
        uart_puts("\033[2J\033[H");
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
