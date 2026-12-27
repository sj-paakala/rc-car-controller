#ifndef HBRIDGE_H
#define HBRIDGE_H

#include <stdint.h>

void hbridge_init(void);
void hbridge_set(int32_t speed);
void hbridge_stop(void);

#endif
