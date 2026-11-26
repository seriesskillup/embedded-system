/* P2.03 — sample answer. Try the problem first! */
#include "../P2.03_reverse_bits/problem.h"

uint8_t reverse8(uint8_t b)
{
    uint8_t r = 0;
    for (int i = 0; i < 8; i++) {
        r = (uint8_t)((r << 1) | (b & 1u));   /* take the lowest bit of b ... */
        b >>= 1;                                /* ... and move to the next one  */
    }
    return r;
}
