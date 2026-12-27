#ifndef HW_TIMER_H
#define HW_TIMER_H

#include <stdint.h>

void hw_timer_init(void);
uint32_t hw_timer_read(void);
void hw_timer_stop(void);

#endif
