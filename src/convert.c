#include "convert.h"
#include "arithmetic.h"
#include "uart.h"

int parse_uint(const char *str, uint32_t *value)
{
    uint32_t result = 0;

    if (!*str)
        return 0;

    while (*str)
    {
        if (*str < '0' || *str > '9')
            return 0;

        uint32_t digit = *str - '0';

        if (result > 429496729u ||
            (result == 429496729u && digit > 5u))
            return 0;

        result = umul32(result, 10u) + digit;
        str++;
    }

    *value = result;
    return 1;
}

void print_uint(uint32_t value)
{
    char buffer[10];
    uint32_t pos = 0;

    do
    {
        uint32_t quotient = udiv32(value, 10u);
        uint32_t remainder = value - umul32(quotient, 10u);

        buffer[pos++] = '0' + remainder;
        value = quotient;
    }
    while (value);

    while (pos)
        uart_putc(buffer[--pos]);
}

int parse_int(const char *str, int32_t *value)
{
    uint32_t negative = 0;
    uint32_t magnitude;

    if (*str == '-')
    {
        negative = 1;
        str++;
    }

    if (!parse_uint(str, &magnitude))
        return 0;

    if (magnitude > 2147483647u)
        return 0;

    *value = negative
        ? -(int32_t)magnitude
        : (int32_t)magnitude;

    return 1;
}

void print_int(int32_t value)
{
    if (value < 0)
    {
        uart_putc('-');
        print_uint(0u - (uint32_t)value);
    }
    else
    {
        print_uint((uint32_t)value);
    }
}
