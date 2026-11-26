/* Chapter 11 labs — check your "Your turn" functions on the PC (no board needed).
 *   cd examples/ch11_stats/lab/pc
 *   gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/stats.c -o check && ./check
 * Each task prints "correct" or "WRONG" with a hint. Speed is measured on the board, not here.
 */
#include <stdio.h>
#include "your_turn.h"

static void report(const char *lab, int ok, const char *hint)
{
    printf("%s: %s", lab, ok ? "correct\n" : "WRONG");
    if (!ok) printf("  (%s)\n", hint);
}

static uint32_t rs = 11u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    /* Lab 11.1 */
    int ok = 1;
    for (int r = 0; r < 300 && ok; r++) {
        fenwick_t f; fen_init(&f); uint32_t total = 0;
        int n = 1 + (int)(rnd() % 200u);
        for (int i = 0; i < n; i++) { uint16_t b = (uint16_t)(rnd() % FEN_N); fen_add(&f, b, 1); total++; }
        for (uint32_t p = 1; p <= 100u; p++) { uint32_t k = (total * p + 99u) / 100u; if (yt_percentile_bin(&f, total, p) != fen_find(&f, k)) ok = 0; }
    }
    report("Lab 11.1 yt_percentile_bin", ok, "k = (total * p + 99) / 100 is ceil(total * p / 100); then fen_find(f, k)");

    /* Lab 11.2 */
    ok = 1;
    for (int r = 0; r < 300 && ok; r++) {
        segmin_t s; uint16_t v[SEG_N];
        for (uint16_t i = 0; i < SEG_N; i++) v[i] = (uint16_t)(rnd() % 4000u);
        seg_build(&s, v);
        uint16_t next = (uint16_t)(rnd() % SEG_N);
        for (uint16_t m = 1; m <= SEG_N && ok; m++) {
            uint16_t want = SEG_NONE;
            for (uint16_t k = 1; k <= m; k++) { uint16_t x = v[(uint16_t)(next + SEG_N - k) % SEG_N]; if (x < want) want = x; }
            if (yt_window_min(&s, next, m) != want) ok = 0;
        }
    }
    report("Lab 11.2 yt_window_min", ok, "the first index is lo = (next + SEG_N - m) % SEG_N; if lo < next, one range [lo, next); otherwise two: [lo, SEG_N) and [0, next), the second only if next > 0");
    return 0;
}
