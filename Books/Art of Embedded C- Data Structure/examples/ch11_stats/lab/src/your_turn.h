/* Chapter 11 labs — the "Your turn" functions (src/your_turn.c). */
#ifndef YOUR_TURN_H
#define YOUR_TURN_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "stats.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Lab 11.1: the bin of the p-th percentile (1 <= p <= 100) of the counts in f, whose total is 'total' (> 0):
 *           the bin where the running total first reaches k = ceil(total * p / 100). */
uint16_t yt_percentile_bin(const fenwick_t *f, uint32_t total, uint32_t p);

/* Lab 11.2: the minimum of the last m values (1 <= m <= SEG_N) of a segment tree used as a ring:
 *           the newest value is at index (next - 1) mod SEG_N, the one before it at (next - 2) mod SEG_N, ... */
uint16_t yt_window_min(const segmin_t *s, uint16_t next, uint16_t m);

#ifdef __cplusplus
}
#endif
#endif
