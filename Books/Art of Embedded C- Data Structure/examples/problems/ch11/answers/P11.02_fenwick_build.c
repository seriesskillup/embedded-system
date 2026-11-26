/* P11.02 — sample answer. Try the problem first! */
#include "../P11.02_fenwick_build/problem.h"

void fen_build(uint32_t t[FB_N + 1u], const uint32_t count[FB_N])
{
    t[0] = 0;
    for (uint32_t j = 1; j <= FB_N; j++) t[j] = count[j - 1u];      /* each block starts with its own bin */
    for (uint32_t j = 1; j <= FB_N; j++) {
        uint32_t p = j + (j & (0u - j));                             /* the block just above: j + lowbit(j) */
        if (p <= FB_N) t[p] += t[j];                                 /* t[j] is complete when it is passed on */
    }
}
