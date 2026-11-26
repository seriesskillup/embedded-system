/* P1.01 — sample answer. Try the problem first! */
#include "../P1.01_worst_compares/problem.h"

uint32_t worst_linear(uint32_t n) { return n; }               /* every entry, when the key is absent */

uint32_t worst_binary(uint32_t n)
{
    uint32_t c = 0;
    while (n > 0u) { n /= 2u; c++; }                            /* floor(log2 n) + 1 halvings */
    return c;
}
