#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

void gpio_set_output(uint32_t pin);
void gpio_write(uint32_t pin, uint32_t value);

#endif
