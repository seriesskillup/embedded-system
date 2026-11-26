/* P2.10 — sample answer. Try the problem first! */
#include "../P2.10_sub_subsets/problem.h"

size_t sub_subsets(uint16_t reach, uint16_t *out)
{
    size_t n = 0;
    uint16_t sub = reach;
    for (;;) {
        out[n++] = sub;
        if (sub == 0u) break;                                    /* the empty set was the last one */
        sub = (uint16_t)((sub - 1u) & reach);                    /* the next smaller subset of reach */
    }
    return n;
}
