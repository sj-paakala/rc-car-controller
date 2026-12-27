#include <stdint.h>
#include "watchdog.h"

#define WDT_FEED (*(volatile uint32_t *)0x60000914u)

void watchdog_feed(void)
{
    WDT_FEED = 0x73u;
}
