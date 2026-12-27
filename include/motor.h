#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>

void motor_init(void);
void motor_set_speed(int32_t speed);
void motor_update(void);
void motor_stop(void);

int32_t motor_get_speed(void);
int32_t motor_get_target(void);

#endif
