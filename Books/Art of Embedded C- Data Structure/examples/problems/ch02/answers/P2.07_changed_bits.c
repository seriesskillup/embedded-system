/* P2.07 — sample answer. Try the problem first! */
#include "../P2.07_changed_bits/problem.h"

int changed_bits(uint32_t before, uint32_t now)
{
    uint32_t d = before ^ now;                /* 1 where a bit changed */
    int n = 0;
    while (d != 0u) { d &= d - 1u; n++; }
    return n;
}
