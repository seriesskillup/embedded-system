/* P3.07 — sample answer. Try the problem first! */
#include "../P3.07_find_point/problem.h"

int32_t find_u16(const uint16_t *a, size_t n, uint16_t key)
{
    size_t lo = 0, hi = n;
    while (lo < hi) {                             /* lower bound, §3.1.3 */
        size_t mid = lo + (hi - lo) / 2u;
        if (a[mid] < key) lo = mid + 1u;
        else              hi = mid;
    }
    return (lo < n && a[lo] == key) ? (int32_t)lo : -1;
}
