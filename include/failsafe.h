#ifndef FAILSAFE_H
#define FAILSAFE_H

#include <stdint.h>

typedef enum
{
    SAFETY_DISARMED = 0,
    SAFETY_ARMED,
    SAFETY_FAULT
} safety_state_t;

int failsafe_arm(void);
void failsafe_disarm(void);
int failsafe_reset(void);

void failsafe_refresh(void);
void failsafe_update(void);
void failsafe_check_isr(void);

safety_state_t failsafe_get_state(void);
uint32_t failsafe_is_tripped(void);
uint32_t failsafe_is_armed(void);

#endif
