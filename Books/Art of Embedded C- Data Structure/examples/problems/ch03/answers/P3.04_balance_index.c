/* P3.04 — sample answer. Try the problem first! */
#include "../P3.04_balance_index/problem.h"

int32_t balance_index(const uint16_t *w, size_t n)
{
    uint32_t total = 0, left = 0;
    for (size_t i = 0; i < n; i++) total += w[i];
    for (size_t i = 0; i < n; i++) {
        if (left == total - left - w[i]) return (int32_t)i;   /* right = total - left - w[i] */
        left += w[i];
    }
    return -1;
}
