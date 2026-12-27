#ifndef SAFETY_TIMER_H
#define SAFETY_TIMER_H

#include <stdint.h>

void safety_timer_init(void);
uint32_t safety_timer_get_ticks(void);

#endif
