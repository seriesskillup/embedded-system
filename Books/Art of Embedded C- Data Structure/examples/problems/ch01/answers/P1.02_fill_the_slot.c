/* P1.02 — sample answer. Try the problem first! */
#include "../P1.02_fill_the_slot/problem.h"

bool pair_for(const uint16_t *len, size_t n, uint32_t space, size_t *i, size_t *j)
{
    if (n < 2u) return false;
    size_t a = 0, b = n - 1u;
    while (a < b) {
        uint32_t s = (uint32_t)len[a] + len[b];
        if (s == space) { *i = a; *j = b; return true; }
        if (s < space) a++;                                       /* len[a] is too small for any partner */
        else b--;                                                 /* len[b] is too large for any partner */
    }
    return false;
}
