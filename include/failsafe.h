#ifndef FAILSAFE_H
#define FAILSAFE_H

#include <stdint.h>

void failsafe_refresh(void);
void failsafe_update(void);
void failsafe_check_isr(void);

uint32_t failsafe_is_tripped(void);

#endif
