/* Chapter 11 — the weak versions from the design-choice boxes. For tests and labs only. */
#include "contrast.h"

void prefix_update(uint32_t *pre, uint16_t n, uint16_t i, int32_t delta, uint32_t *writes)
{
    for (uint16_t j = (uint16_t)(i + 1u); j <= n; j++) { pre[j] = (uint32_t)((int32_t)pre[j] + delta); (*writes)++; }
}

uint16_t hist_find(const uint32_t *hist, uint16_t bins, uint32_t k, uint32_t *reads)
{
    uint32_t run = 0;
    for (uint16_t b = 0; b < bins; b++) { (*reads)++; run += hist[b]; if (run >= k) return b; }
    return (uint16_t)(bins - 1u);
}

uint16_t ring_min_rescan(const uint16_t *ring, uint16_t n, uint16_t next, uint16_t m, uint32_t *reads)
{
    uint16_t best = SEG_NONE;
    for (uint16_t k = 1; k <= m; k++) {                    /* the newest first, m values back */
        uint16_t v = ring[(uint16_t)(next + n - k) % n];
        (*reads)++;
        if (v < best) best = v;
    }
    return best;
}
