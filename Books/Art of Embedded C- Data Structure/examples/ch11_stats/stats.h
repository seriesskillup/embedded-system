/* Chapter 11 — Trees for Statistics. Portable C17, no heap allocation, no recursion.
 * §11.1.3 a percentile from a histogram; §11.2 a Fenwick tree: running totals and percentiles of counts that change;
 * §11.3 a bottom-up segment tree: the minimum of any range of values that change. */
#ifndef STATS_H
#define STATS_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* §11.1.3 the bin where the running total of hist[] first reaches ceil(total * pct / 100) (at least rank 1) */
uint16_t hist_percentile(const uint32_t *hist, uint16_t bins, uint32_t total, uint32_t pct);

/* §11.2 a Fenwick tree of FEN_N counters (bins 0 .. FEN_N-1); FEN_N must be a power of 2 for fen_find */
#ifndef FEN_N
#define FEN_N 64u
#endif
typedef struct { uint32_t t[FEN_N + 1u]; } fenwick_t;          /* t[0] is unused */
void     fen_init(fenwick_t *f);
void     fen_add(fenwick_t *f, uint16_t i, int32_t delta);     /* i in [0, FEN_N) */
uint32_t fen_prefix(const fenwick_t *f, uint16_t i);            /* the sum of the bins [0, i) */
uint16_t fen_find(const fenwick_t *f, uint32_t k);              /* the smallest i with prefix(i + 1) >= k; k >= 1 */

/* §11.3 a bottom-up segment tree of SEG_N values, keeping the minimum of every block */
#ifndef SEG_N
#define SEG_N 64u
#endif
#define SEG_NONE 0xFFFFu                                        /* "no value": larger than every reading */
typedef struct { uint16_t t[2u * SEG_N]; } segmin_t;            /* t[1] = the minimum of all; leaves t[SEG_N ..] */
void     seg_init(segmin_t *s);                                 /* every value SEG_NONE */
void     seg_build(segmin_t *s, const uint16_t *x);             /* from SEG_N values, in O(SEG_N) */
void     seg_set(segmin_t *s, uint16_t i, uint16_t v);          /* value i = v, then its parents */
uint16_t seg_min(const segmin_t *s, uint16_t l, uint16_t r);    /* the minimum of the values [l, r), r > l */
#endif
