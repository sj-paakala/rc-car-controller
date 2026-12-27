#ifndef CPU_TIMER_H
#define CPU_TIMER_H

#include <stdint.h>

uint32_t cpu_timer_read(void);
uint32_t cpu_timer_compare_read(void);
void cpu_timer_compare_write(uint32_t value);

#endif
