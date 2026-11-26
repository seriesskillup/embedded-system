/* P3.05 — sample answer. Try the problem first! */
#include "../P3.05_busiest_window/problem.h"

size_t busiest_window(const uint16_t *x, size_t n, size_t w)
{
    uint32_t sum = 0;
    for (size_t i = 0; i < w; i++) sum += x[i];             /* the first window */
    uint32_t best = sum;
    size_t at = 0;
    for (size_t s = 1; s + w <= n; s++) {
        sum = sum + x[s + w - 1u] - x[s - 1u];              /* one reading in, one out */
        if (sum > best) { best = sum; at = s; }
    }
    (void)n;
    return at;
}
