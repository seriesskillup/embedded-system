/* P3.02 — sample answer. Try the problem first! */
#include "../P3.02_unique_events/problem.h"

size_t unique_sorted(uint16_t *a, size_t n)
{
    if (n == 0u) return 0u;
    size_t k = 1u;                                /* a[0] is always kept */
    for (size_t i = 1u; i < n; i++)
        if (a[i] != a[k - 1u]) a[k++] = a[i];
    return k;
}
