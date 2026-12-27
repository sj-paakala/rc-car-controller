#include "pinmux.h"

#define REG32(addr) (*(volatile uint32_t *)(addr))

#define GPIO4_MUX 0x6000083Cu
#define GPIO5_MUX 0x60000840u

#define FUNC_MASK ((3u << 4) | (1u << 8))

void pinmux_select_gpio(uint32_t pin)
{
    switch (pin)
    {
        case 4:
            REG32(GPIO4_MUX) &= ~FUNC_MASK;
            break;

        case 5:
            REG32(GPIO5_MUX) &= ~FUNC_MASK;
            break;
    }
}
