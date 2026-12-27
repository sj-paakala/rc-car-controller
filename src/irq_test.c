#include <stdint.h>
#include "irq_test.h"
#include "interrupt.h"
#include "gpio.h"
#include "watchdog.h"
#include "uart.h"
#include "cpu.h"

#define REG32(addr) (*(volatile uint32_t *)(addr))

#define FRC1_LOAD REG32(0x60000600u)
#define FRC1_CTRL REG32(0x60000608u)
#define FRC1_INT  REG32(0x6000060Cu)

#define TIMER_ENABLE (1u << 7)
#define TIMER_RELOAD (1u << 6)
#define TIMER_DIV16  (1u << 2)

#define EDGE_INT_ENABLE REG32(0x3FF00004u)
#define FRC1_EDGE_ENABLE (1u << 1)

static volatile uint32_t irq_count = 0;

static void print_hex(uint32_t value)
{

    static const char digits[] = "0123456789ABCDEF";

    uart_puts("0x");

    for (int i = 28; i >= 0; i -= 4)
    {
        uart_putc(digits[(value >> i) & 0xFu]);
    }

    uart_puts("\r\n");
}

static volatile uint32_t led_state = 1;

static void timer_isr(void *arg, void *frame)
{
    (void)arg;
    (void)frame;

    FRC1_INT = 0;

    led_state ^= 1u;
    gpio_write(2u, led_state);

    irq_count++;
}

void irq_test(void)
{
    ets_isr_mask(1u << FRC1_INTERRUPT);

    FRC1_CTRL = 0;
    FRC1_INT = 0;

    ets_isr_attach(FRC1_INTERRUPT, timer_isr, 0);

    EDGE_INT_ENABLE |= FRC1_EDGE_ENABLE;

    FRC1_LOAD = 2500000u;

    FRC1_CTRL = TIMER_ENABLE |
                TIMER_RELOAD |
                TIMER_DIV16;

    ets_isr_unmask(1u << FRC1_INTERRUPT);

    uart_puts("PS: ");
    print_hex(cpu_read_ps());

    uart_puts("INTENABLE: ");
    print_hex(cpu_read_intenable());

    uart_puts("INTERRUPT: ");
    print_hex(cpu_read_interrupt());

    uart_puts("Interrupt test started\r\n");

    uint32_t last_count = 0;

while (1)
{
    watchdog_feed();

    if (irq_count != last_count)
    {
        last_count = irq_count;

        uart_puts("IRQ count: ");
        print_hex(last_count);
    }

    if (uart_available())
    {
        char c = uart_getc();
        uart_putc(c);
    }
}
}
