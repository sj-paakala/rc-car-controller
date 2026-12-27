#include "uart.h"
#include "watchdog.h"

#define REG32(addr) (*(volatile uint32_t *)(addr))

#define UART_BASE    0x60000000u
#define UART_FIFO    (UART_BASE + 0x00u)
#define UART_CLKDIV  (UART_BASE + 0x14u)
#define UART_STATUS  (UART_BASE + 0x1Cu)

#define UART_CLOCK   80000000u
#define UART_BAUD    115200u

void uart_init(void)
{
    REG32(UART_CLKDIV) = UART_CLOCK / UART_BAUD;
}

void uart_putc(char c)
{
    while (((REG32(UART_STATUS) >> 16) & 0xFFu) >= 126u)
    {
        watchdog_feed();
    }

    REG32(UART_FIFO) = (uint8_t)c;
}

void uart_puts(const char *str)
{
    while (*str)
    {
        uart_putc(*str++);
    }
}

uint32_t uart_available(void)
{
    return REG32(UART_STATUS) & 0xFFu;
}

char uart_getc(void)
{
    while (!uart_available())
    {
        watchdog_feed();
    }

    return (char)(REG32(UART_FIFO) & 0xFFu);
}
