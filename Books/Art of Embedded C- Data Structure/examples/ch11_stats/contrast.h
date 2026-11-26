/* Chapter 11 — the weak versions from the design-choice boxes. For tests and labs only. */
#ifndef CH11_CONTRAST_H
#define CH11_CONTRAST_H
#include "stats.h"
/* §11.2 a prefix-sum array under updates: one update rewrites every later total */
void     prefix_update(uint32_t *pre, uint16_t n, uint16_t i, int32_t delta, uint32_t *writes);
/* §11.2 the walk over a plain histogram for a rank k, counting the bins it reads */
uint16_t hist_find(const uint32_t *hist, uint16_t bins, uint32_t k, uint32_t *reads);
/* §11.3 the minimum of the last m of n values kept in a ring (newest at index (next - 1) mod n), by a rescan */
uint16_t ring_min_rescan(const uint16_t *ring, uint16_t n, uint16_t next, uint16_t m, uint32_t *reads);
#endif
