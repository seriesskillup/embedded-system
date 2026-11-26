/* Lab 11.1 (§11.2) — a live percentile.
 * 16 soil nodes, each in one of 64 moisture bins; 1000 packets, each moves one node to a new bin (a slow random
 * walk). After every packet: the 10th percentile from the Fenwick tree (fen_find) and from a walk over a plain
 * histogram (§11.1.3); they must agree. Then the cycles of one update and of one percentile, both ways, for a
 * percentile in a low bin and in a high bin. Then your percentile function.
 */
#include <AecBench.h>
#include "stats.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

static fenwick_t f;
static uint32_t hist[FEN_N];

static uint32_t reads;                                      /* hist_find (contrast.c) counts the bins it reads */
static uint16_t walk(const uint32_t *h, uint32_t k) { return hist_find(h, FEN_N, k, &reads); }

void lab_11_1(void)
{
    bench_println("Lab 11.1: a live percentile (16 nodes, 64 bins)");
    uint8_t bin[16]; uint32_t seed = 95u, differ = 0;
    fen_init(&f); for (uint16_t b = 0; b < FEN_N; b++) hist[b] = 0;
    for (int n = 0; n < 16; n++) { bin[n] = (uint8_t)(20u + lab_rand(&seed) % 20u); fen_add(&f, bin[n], 1); hist[bin[n]]++; }
    for (int pk = 0; pk < 1000; pk++) {
        int n = (int)(lab_rand(&seed) % 16u);
        int nb = (int)bin[n] + (int)(lab_rand(&seed) % 5u) - 2;
        if (nb < 0) nb = 0;
        if (nb > (int)FEN_N - 1) nb = (int)FEN_N - 1;
        fen_add(&f, bin[n], -1); hist[bin[n]]--;              /* the old bin out ... */
        bin[n] = (uint8_t)nb;
        fen_add(&f, bin[n], +1); hist[bin[n]]++;              /* ... the new bin in */
        if (fen_find(&f, 2u) != walk(hist, 2u)) differ++; /* 10 % of 16 nodes: k = ceil(1.6) = 2 */
    }
    bench_print("  1000 packets: the two percentiles differed "); bench_print_u32(differ); bench_println(" times");
    bench_print("  10th percentile now: bin "); bench_print_u32(fen_find(&f, 2u));
    bench_print(", median: bin "); bench_print_u32(fen_find(&f, 8u)); bench_println("");

    uint32_t mn, mx;
    bench_println("One operation (cycles):");
    AEC_MEASURE(mn, mx, { fen_add(&f, 30u, +1); fen_add(&f, 30u, -1); }); bench_print_row("  fen_add x 2 (out, in)        ", mn, mx);
    AEC_MEASURE(mn, mx, { hist[30]++; hist[30]--; });                       bench_print_row("  histogram x 2 (out, in)      ", mn, mx);
    AEC_MEASURE(mn, mx, g_sink = fen_find(&f, 2u));                         bench_print_row("  fen_find, 10th percentile    ", mn, mx);
    AEC_MEASURE(mn, mx, g_sink = walk(hist, 2u));                      bench_print_row("  histogram walk, 10th         ", mn, mx);
    AEC_MEASURE(mn, mx, g_sink = fen_find(&f, 16u));                        bench_print_row("  fen_find, 100th (the top)    ", mn, mx);
    AEC_MEASURE(mn, mx, g_sink = walk(hist, 16u));                     bench_print_row("  histogram walk, 100th        ", mn, mx);

    bench_println("Your turn: percentiles 10, 50, 90, 100 (yours / the book's)");
    static const uint32_t pc[4] = { 10u, 50u, 90u, 100u };
    for (int i = 0; i < 4; i++) {
        uint32_t k = (16u * pc[i] + 99u) / 100u;
        bench_print("  p"); bench_print_u32(pc[i]); bench_print(": bin "); bench_print_u32(yt_percentile_bin(&f, 16u, pc[i]));
        bench_print(" / "); bench_print_u32(fen_find(&f, k)); bench_println("");
    }
}
