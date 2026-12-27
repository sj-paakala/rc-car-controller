#include <stdint.h>
#include "shell.h"
#include "uart.h"
#include "gpio.h"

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
