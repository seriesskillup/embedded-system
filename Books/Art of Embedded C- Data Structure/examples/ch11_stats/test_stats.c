/* Chapter 11 — host-test of the histogram percentile, the Fenwick tree and the segment tree.
 * gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_stats.c stats.c -o t && ./t
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "stats.h"

int main(void)
{
    srand(11);
    /* §11.1.3: the book's histogram (Figure 11.2, Table 11.3), and two small ones */
    { const uint32_t c12[8] = { 0, 3, 5, 2, 0, 1, 0, 1 }; assert(hist_percentile(c12, 8, 12, 50) == 2); assert(hist_percentile(c12, 8, 12, 10) == 1);
      const uint32_t h[4] = { 1, 2, 1, 3 }; assert(hist_percentile(h, 4, 7, 50) == 2); assert(hist_percentile(h, 4, 7, 100) == 3);
      const uint32_t g[4] = { 5, 0, 3, 2 }; assert(hist_percentile(g, 4, 10, 90) == 3); assert(hist_percentile(g, 4, 10, 1) == 0); }
    /* §11.2 Fenwick against a direct computation */
    for (int trial = 0; trial < 300; trial++) {
        fenwick_t f; fen_init(&f); uint32_t x[FEN_N] = {0};
        for (int op = 0; op < 200; op++) { uint16_t i = (uint16_t)((unsigned)rand() % FEN_N); int32_t d = rand() % 10; fen_add(&f, i, d); x[i] += (uint32_t)d;
            if (rand() % 4 == 0 && x[i] > 0) { fen_add(&f, i, -1); x[i]--; }
            uint16_t q = (uint16_t)((unsigned)rand() % (FEN_N + 1)); uint32_t s = 0; for (uint16_t j = 0; j < q; j++) s += x[j]; assert(fen_prefix(&f, q) == s); }
        uint32_t total = fen_prefix(&f, FEN_N);
        if (total) for (int rep = 0; rep < 20; rep++) { uint32_t k = 1u + (uint32_t)rand() % total; uint16_t i = fen_find(&f, k);
            assert(fen_prefix(&f, (uint16_t)(i + 1u)) >= k && (i == 0 || fen_prefix(&f, i) < k));
            uint32_t pct = 1u + (uint32_t)rand() % 100u; assert(fen_find(&f, (total * pct + 99u) / 100u) == hist_percentile(x, FEN_N, total, pct)); }
    }
    { /* the book's trace (Table 11.6): counts {0, 3, 5, 2, 0, 1, 0, 1} in 8 of the 64 bins */
      fenwick_t f; fen_init(&f); const uint32_t cnt[8] = { 0, 3, 5, 2, 0, 1, 0, 1 };
      for (uint16_t i = 0; i < 8; i++) fen_add(&f, i, (int32_t)cnt[i]);
      assert(f.t[1] == 0 && f.t[2] == 3 && f.t[3] == 5 && f.t[4] == 10 && f.t[6] == 1 && f.t[8] == 12);
      assert(fen_prefix(&f, 2) == 3 && fen_prefix(&f, 3) == 8 && fen_find(&f, 6) == 2);
      fen_add(&f, 1, -1); fen_add(&f, 3, +1);                       /* Check yourself 1 */
      assert(f.t[2] == 2 && f.t[4] == 10 && f.t[8] == 12 && fen_find(&f, 6) == 2); }
    /* §11.3 segment tree against a direct computation */
    for (int trial = 0; trial < 300; trial++) {
        segmin_t sg; uint16_t y[SEG_N]; for (int i = 0; i < (int)SEG_N; i++) y[i] = (uint16_t)rand(); seg_build(&sg, y);
        for (int op = 0; op < 100; op++) {
            if (rand() % 2) { uint16_t i = (uint16_t)((unsigned)rand() % SEG_N), v = (uint16_t)rand(); seg_set(&sg, i, v); y[i] = v; }
            uint16_t l = (uint16_t)((unsigned)rand() % SEG_N), r = (uint16_t)(l + 1 + (unsigned)rand() % (SEG_N - l)); uint16_t m = 0xFFFF;
            for (uint16_t j = l; j < r; j++) if (y[j] < m) m = y[j];
            assert(seg_min(&sg, l, r) == m);
        }
    }
    { /* the book's example (Figure 11.4, Table 11.8) with 8 leaves at the start of the 64 */
      segmin_t sg; seg_init(&sg); assert(sg.t[1] == SEG_NONE);
      const uint16_t m8[8] = { 1310, 1220, 1405, 1180, 1530, 1460, 1250, 1390 };
      for (uint16_t i = 0; i < 8; i++) seg_set(&sg, i, m8[i]);
      assert(seg_min(&sg, 1, 6) == 1180 && seg_min(&sg, 4, 8) == 1250 && seg_min(&sg, 6, 7) == 1250 && sg.t[1] == 1180);
      seg_set(&sg, 3, 1600); assert(seg_min(&sg, 1, 6) == 1220); }   /* Check yourself 2 */
    puts("ch11 tests: all passed");
    return 0;
}
