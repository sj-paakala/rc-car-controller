#ifndef CONVERT_H
#define CONVERT_H

#include <stdint.h>

int parse_uint(const char *str, uint32_t *value);
void print_uint(uint32_t value);

int parse_int(const char *str, int32_t *value);
void print_int(int32_t value);

#endif
