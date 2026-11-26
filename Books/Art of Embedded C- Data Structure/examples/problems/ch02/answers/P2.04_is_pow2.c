/* P2.04 — sample answer. Try the problem first! */
#include "../P2.04_is_pow2/problem.h"

bool is_pow2(uint32_t x)
{
    return x != 0u && (x & (x - 1u)) == 0u;   /* exactly one 1 bit */
}
