/* Chapter 11 — shows where each weak version fails, with numbers for the book.
 * gcc -std=c17 -Wall -Wextra -O2 test_contrast.c contrast.c stats.c -o c && ./c
 */
#include <assert.h>
#include <stdio.h>
#include "contrast.h"

static uint32_t rng = 99u;
static uint32_t rnd(void) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; }

static uint16_t seg_min_count(const segmin_t *s, uint16_t l, uint16_t r, uint32_t *reads)   /* seg_min, counting its reads */
{
    uint16_t m = SEG_NONE;
    for (uint32_t a = SEG_N + l, b = SEG_N + r; a < b; a >>= 1, b >>= 1) {
        if (a & 1u) { (*reads)++; if (s->t[a] < m) m = s->t[a]; a++; }
        if (b & 1u) { (*reads)++; b--; if (s->t[b] < m) m = s->t[b]; }
    }
    return m;
}
static uint16_t window_min(const segmin_t *s, uint16_t next, uint16_t m, uint32_t *reads)   /* the last m of a ring of SEG_N */
{
    uint16_t lo = (uint16_t)((next + SEG_N - m) % SEG_N);
    if (lo < next) return seg_min_count(s, lo, next, reads);              /* one range */
    uint16_t a = seg_min_count(s, lo, SEG_N, reads);                      /* it wraps: two ranges */
    uint16_t b = next ? seg_min_count(s, 0, next, reads) : SEG_NONE;
    return a < b ? a : b;
}

int main(void)
{
    /* 1. 64 bins: writes per update, prefix array vs Fenwick (1000 updates of +1 in random bins) */
    uint32_t pre[65] = {0}, w = 0, wmax = 0, fw = 0, fwmax = 0; fenwick_t f; fen_init(&f); uint32_t hist[64] = {0};
    for (int r = 0; r < 1000; r++) { uint16_t i = (uint16_t)(rnd() % 64u); uint32_t a = 0; prefix_update(pre, 64, i, 1, &a); w += a; if (a > wmax) wmax = a;
        uint32_t b = 0; for (uint32_t j = (uint32_t)i + 1u; j <= FEN_N; j += j & (0u - j)) b++; fw += b; if (b > fwmax) fwmax = b;
        fen_add(&f, i, 1); hist[i]++; }
    printf("64 bins, 1000 updates: prefix array %.1f writes per update (worst %u); Fenwick %.2f (worst %u); histogram 1\n", w / 1000.0, wmax, fw / 1000.0, fwmax);
    /* 2. a percentile: reads of the histogram walk vs Fenwick find (16 nodes, 64 bins, a slow random walk of the values) */
    { uint8_t bin[16]; uint32_t h2[64] = {0}; fenwick_t g; fen_init(&g); uint32_t rd10 = 0, rd50 = 0, rdmax = 0, n = 0;
      for (int k = 0; k < 16; k++) { bin[k] = (uint8_t)(20u + rnd() % 20u); h2[bin[k]]++; fen_add(&g, bin[k], 1); }
      for (int pk = 0; pk < 1000; pk++) { int k = (int)(rnd() % 16u); int nb = (int)bin[k] + (int)(rnd() % 5u) - 2; if (nb < 0) nb = 0; if (nb > 63) nb = 63;
          h2[bin[k]]--; fen_add(&g, bin[k], -1); bin[k] = (uint8_t)nb; h2[bin[k]]++; fen_add(&g, bin[k], 1);
          uint32_t a = 0, b = 0; assert(hist_find(h2, 64, 2, &a) == fen_find(&g, 2)); assert(hist_find(h2, 64, 8, &b) == fen_find(&g, 8));
          rd10 += a; rd50 += b; if (b > rdmax) rdmax = b; n++; }
      printf("16 nodes, 1000 packets: histogram walk reads %.1f bins for the 10th percentile, %.1f for the median (worst %u); Fenwick find 7 reads\n",
             rd10 / (double)n, rd50 / (double)n, rdmax); }
    /* 3. the driest of the last 60 minutes: a rescan of the ring vs the segment tree, over 1000 minutes */
    { uint16_t ring[64]; segmin_t s; seg_init(&s); for (int i = 0; i < 64; i++) ring[i] = SEG_NONE; uint16_t next = 0;
      uint32_t reads = 0, sreads = 0, smax = 0, q = 0;
      for (int m = 0; m < 1000; m++) { uint16_t v = (uint16_t)(900u + rnd() % 1600u); ring[next] = v; seg_set(&s, next, v); next = (uint16_t)((next + 1u) & 63u);
          uint32_t r = 0, sr = 0; uint16_t a = ring_min_rescan(ring, 64, next, 60, &r);
          uint16_t b = window_min(&s, next, 60, &sr);
          assert(a == b); reads += r; sreads += sr; if (sr > smax) smax = sr; q++; }
      printf("the driest of the last 60 of 64 minutes, 1000 minutes: rescan %.0f reads per question; segment tree %.1f reads (worst %u), 7 writes per minute\n",
             reads / (double)q, sreads / (double)q, smax); }
    puts("ch11 contrast tests: all passed");
    return 0;
}
