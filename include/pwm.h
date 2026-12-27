#ifndef PWM_H
#define PWM_H

#include <stdint.h>

void pwm_run(uint32_t pin,
             uint32_t duty,
             uint32_t frequency,
             uint32_t duration_ms,
             uint32_t active_low);

#endif
