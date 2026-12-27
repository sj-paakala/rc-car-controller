#include "arithmetic.h"

uint32_t udiv32(uint32_t a, uint32_t b)
{
    if (b == 0)
        return 0;

    uint32_t quotient = 0;
    uint32_t bit = 1;

    while (b <= (a >> 1))
    {
        b <<= 1;
        bit <<= 1;
    }

    while (bit)
    {
        if (a >= b)
        {
            a -= b;
            quotient |= bit;
        }

        b >>= 1;
        bit >>= 1;
    }

    return quotient;
}

uint32_t umul32(uint32_t a, uint32_t b)
{
    uint32_t result = 0;

    while (b)
    {
        if (b & 1u)
            result += a;

        a <<= 1;
        b >>= 1;
    }

    return result;
}
