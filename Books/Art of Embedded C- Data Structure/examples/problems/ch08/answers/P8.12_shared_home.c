/* P8.12 — sample answer. Try the problem first! */
#include "../P8.12_shared_home/problem.h"

#include <math.h>

double p_shared(unsigned n, unsigned m)
{
    double none = 1.0;                                    /* all home slots different */
    for (unsigned k = 0; k < n; k++) {
        if (k >= m) return 1.0;                           /* more keys than slots: sure */
        none *= (double)(m - k) / (double)m;
    }
    return 1.0 - none;
}

unsigned n_for_half(unsigned m)
{
    unsigned n = 1;
    while (p_shared(n, m) < 0.5) n++;
    return n;
}
