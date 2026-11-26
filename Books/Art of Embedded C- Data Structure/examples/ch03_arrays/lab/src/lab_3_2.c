/* Lab 3.2 (§3.3) — the time of a range query: sum the range, or subtract two prefix sums.
 * One day of samples, one per minute: 1 440 samples, 1 441 totals.
 */
#include <AecBench.h>
#include "arrays.h"
#include "contrast.h"
#include "your_turn.h"

#define DAY 1440u
static uint16_t x[DAY];                          /* 12-bit samples: 2 880 bytes      */
static uint32_t pre[DAY + 1u];                   /* 32-bit totals:  5 764 bytes      */
static uint16_t pre16[DAY + 1u];                 /* your turn, 16-bit: 2 882 bytes   */
static volatile size_t v_l, v_r;

static void query(const char *what, size_t l, size_t r)
{
    v_l = l;  v_r = r;
    bench_print(what);  bench_println("");
    BENCH("  sum the range   range_sum_naive", g_sink = range_sum_naive(x, v_l, v_r));
    BENCH("  prefix sums     range_sum",       g_sink = range_sum(pre, v_l, v_r));
}

void lab_3_2(void)
{
    for (size_t i = 0; i < DAY; i++) x[i] = (uint16_t)((i * 7u) % 4096u);   /* a 12-bit pattern */

    bench_println("Lab 3.2: range queries on one day of samples (cycles)");
    BENCH("build, once      prefix_build", prefix_build(x, DAY, pre));
    query("range of 60 samples (one hour)",   600u, 660u);
    query("range of 1 440 samples (the day)",   0u, DAY);

    bench_println("Your turn: 16-bit totals, average of the last 16 samples");
    prefix16_build_mine(x, DAY, pre16);
    v_l = 1000u;  v_r = 1016u;
    BENCH("  yours           range16_avg_mine", g_sink = range16_avg_mine(pre16, v_l, v_r));
    size_t bad_at = DAY;
    for (size_t l = 0; l + 16u <= DAY; l++) {                        /* every window of 16 */
        uint16_t want = (uint16_t)(range_sum_naive(x, l, l + 16u) / 16u);
        if (range16_avg_mine(pre16, l, l + 16u) != want) { bad_at = l; break; }
    }
    if (bad_at == DAY) bench_println("  yours: correct for every window of 16 samples");
    else { bench_print("  yours: WRONG, first at l = ");  bench_print_u32((uint32_t)bad_at);  bench_println(""); }
    bench_println("RAM of the totals: 32-bit 5 764 bytes, 16-bit 2 882 bytes.");
}
