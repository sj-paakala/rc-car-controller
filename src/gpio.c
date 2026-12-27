#include "gpio.h"

#define REG32(addr) (*(volatile uint32_t *)(addr))

#define GPIO_BASE       0x60000300u
#define GPIO_OUT_W1TS   (GPIO_BASE + 0x04u)
#define GPIO_OUT_W1TC   (GPIO_BASE + 0x08u)
#define GPIO_ENABLE_SET (GPIO_BASE + 0x10u)

void gpio_set_output(uint32_t pin)
{
    REG32(GPIO_ENABLE_SET) = (1u << pin);
}

void gpio_write(uint32_t pin, uint32_t value)
{
    if (value)
        REG32(GPIO_OUT_W1TS) = (1u << pin);
    else
        REG32(GPIO_OUT_W1TC) = (1u << pin);
}
