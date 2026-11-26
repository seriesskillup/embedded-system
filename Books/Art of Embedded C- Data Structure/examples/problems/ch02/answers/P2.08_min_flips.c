/* P2.08 — sample answer. Try the problem first! */
#include "../P2.08_min_flips/problem.h"

static int ref_count(uint32_t x) { int n = 0; while (x) { x &= x - 1u; n++; } return n; }
int min_flips(uint32_t a, uint32_t b, uint32_t c)
{
    uint32_t need_one  = ~(a | b) & c;        /* c = 1, both 0: one change */
    uint32_t need_zero = ~c;                  /* c = 0: every 1 in a and b must change */
    return ref_count(need_one) + ref_count(a & need_zero) + ref_count(b & need_zero);
}
