/* Chapter 3 project — stats (see stats.h). */
#include "stats.h"

void stats_last(const history_t *h, uint32_t n_last, stats_t *s)
{
    uint32_t n = n_last < history_len(h) ? n_last : history_len(h);
    s->n = n;
    s->avg = s->min = s->max = 0;
    if (n == 0u) return;
    int32_t sum = history_sum(h, n);                    /* one subtraction */
    int32_t half = (int32_t)(n / 2u);
    s->avg = (int16_t)((sum >= 0 ? sum + half : sum - half) / (int32_t)n);   /* round half away from 0 */
    int16_t mn, mx;
    history_minmax(h, n, &mn, &mx);                     /* the only O(n) part of a report */
    s->min = mn;
    s->max = mx;
}
