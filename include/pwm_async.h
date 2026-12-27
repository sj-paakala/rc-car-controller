#ifndef PWM_ASYNC_H
#define PWM_ASYNC_H

#include <stdint.h>

void pwm_async_init(uint32_t pin, uint32_t active_low);
void pwm_async_set(uint32_t duty);
void pwm_async_update(void);
void pwm_async_stop(void);

#endif
