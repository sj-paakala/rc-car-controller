#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(void);
void uart_putc(char c);
void uart_puts(const char *str);

uint32_t uart_available(void);
char uart_getc(void);

#endif
