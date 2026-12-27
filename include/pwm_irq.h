#ifndef PWM_IRQ_H
#define PWM_IRQ_H

#include <stdint.h>

void pwm_irq_init(uint32_t pin, uint32_t active_low);
void pwm_irq_set(uint32_t duty);
void pwm_irq_stop(void);

void pwm_irq_emergency_stop(void);

#endif
