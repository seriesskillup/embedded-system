/* P2.02 — sample answer. Try the problem first! */
#include "../P2.02_bits_table/problem.h"

void bits_table(uint8_t t[256])
{
    t[0] = 0;
    for (int i = 1; i < 256; i++) t[i] = (uint8_t)(t[i >> 1] + (i & 1));   /* reuse t[i/2] */
}
