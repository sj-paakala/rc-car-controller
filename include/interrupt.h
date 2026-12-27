#ifndef INTERRUPT_H
#define INTERRUPT_H

#include <stdint.h>

typedef void (*isr_handler_t)(void *, void *);

void ets_isr_attach(int interrupt,
                    isr_handler_t handler,
                    void *arg);

void ets_isr_mask(uint32_t mask);
void ets_isr_unmask(uint32_t mask);

#define FRC1_INTERRUPT 9u

#endif
