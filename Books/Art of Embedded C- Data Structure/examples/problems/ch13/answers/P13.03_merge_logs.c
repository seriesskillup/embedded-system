/* P13.03 — sample answer. Try the problem first! */
#include "../P13.03_merge_logs/problem.h"

static bool before(uint32_t x, uint32_t y) { return (int32_t)(x - y) < 0; }   /* wrap-safe */

size_t merge_logs(const logline_t *a, size_t na, const logline_t *b, size_t nb, logline_t *out)
{
    size_t i = 0, j = 0, k = 0;
    while (i < na && j < nb) out[k++] = before(b[j].t_ms, a[i].t_ms) ? b[j++] : a[i++];   /* equal: a first */
    while (i < na) out[k++] = a[i++];
    while (j < nb) out[k++] = b[j++];
    return k;
}
