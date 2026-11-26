/* P3.03 — sample answer. Try the problem first! */
#include "../P3.03_merge_logs/problem.h"

void merge_logs(uint32_t *a, size_t na, const uint32_t *b, size_t nb)
{
    size_t i = na, j = nb, k = na + nb;           /* read a[i-1], b[j-1]; write a[k-1] */
    while (j > 0u) {                              /* when b is used up, a is already in place */
        if (i > 0u && a[i - 1u] > b[j - 1u]) a[--k] = a[--i];
        else                                 a[--k] = b[--j];
    }
}
