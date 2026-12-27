#include "hw_timer.h"

#define REG32(addr) (*(volatile uint32_t *)(addr))

#define FRC1_LOAD  REG32(0x60000600u)
#define FRC1_COUNT REG32(0x60000604u)
#define FRC1_CTRL  REG32(0x60000608u)

#define TIMER_ENABLE (1u << 7)
#define TIMER_RELOAD (1u << 6)
#define TIMER_DIV16  (1u << 2)

void hw_timer_init(void)
{
    FRC1_CTRL = 0;

    FRC1_CTRL = TIMER_ENABLE |
                TIMER_RELOAD |
                TIMER_DIV16;

    FRC1_LOAD = 5000000u;
}

uint32_t hw_timer_read(void)
{
    return FRC1_COUNT & 0x7FFFFFu;
}

void hw_timer_stop(void)
{
    FRC1_CTRL = 0;
}
