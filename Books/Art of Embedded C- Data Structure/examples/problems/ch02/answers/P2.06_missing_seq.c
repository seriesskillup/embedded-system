/* P2.06 — sample answer. Try the problem first! */
#include "../P2.06_missing_seq/problem.h"

uint32_t missing_seq(const uint32_t *seq, uint32_t n)
{
    uint32_t r = n;                           /* the number n itself */
    for (uint32_t i = 0; i < n; i++) r ^= i ^ seq[i];   /* 0..n-1 and every arrival */
    return r;
}
