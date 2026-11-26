/* P8.11 — sample answer. Try the problem first! */
#include <math.h>
#include "../P8.11_id_bits/problem.h"

#include <math.h>

unsigned id_bits(uint32_t n, double p)
{
    for (unsigned b = 1; b <= 64u; b++) {
        double m = ldexp(1.0, (int)b), none = 1.0;
        if ((double)n > m) continue;                       /* more devices than IDs: a repeat is sure */
        for (uint32_t k = 0; k < n; k++) none *= (m - k) / m;
        if (1.0 - none <= p) return b;
    }
    return 64u;
}
