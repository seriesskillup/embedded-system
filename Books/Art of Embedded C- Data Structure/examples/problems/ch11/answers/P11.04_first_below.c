/* P11.04 — sample answer. Try the problem first! */
#include "../P11.04_first_below/problem.h"

uint16_t first_below(const segmin_t *s, uint16_t l, uint16_t x)
{
    uint32_t a = SEG_N + l, b = 2u * SEG_N, hit = 0;
    uint32_t right[8]; int nr = 0;                                    /* blocks taken from the right end, in reverse */
    for (; a < b; a >>= 1, b >>= 1) {                                 /* phase 1: the blocks of [l, SEG_N), left to right */
        if (a & 1u) { if (s->t[a] < x) { hit = a; break; } a++; }
        if (b & 1u) right[nr++] = --b;
    }
    while (hit == 0u && nr > 0) { uint32_t c = right[--nr]; if (s->t[c] < x) hit = c; }
    if (hit == 0u) return SEG_N;
    while (hit < SEG_N)                                               /* phase 2: down to the leftmost leaf below x */
        hit = (s->t[2u * hit] < x) ? 2u * hit : 2u * hit + 1u;
    return (uint16_t)(hit - SEG_N);
}
