/* P2.01 — sample answer. Try the problem first! */
#include "../P2.01_count_ones/problem.h"

int count_ones(uint32_t x)
{
    int n = 0;
    while (x != 0u) { x &= x - 1u; n++; }   /* Kernighan: one pass per 1 bit */
    return n;
}
