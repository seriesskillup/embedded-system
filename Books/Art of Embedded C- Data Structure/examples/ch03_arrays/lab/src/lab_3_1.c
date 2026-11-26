/* Lab 3.1 (§3.2) — write index vs erase-by-shift, and your version (your_turn.c).
 * Both filters change the array, so the sketch refills it before every run (the refill is not
 * timed). The shift version can take longer than 1 ms (the SysTick limit), so every version is
 * timed with micros(): the best of 5 runs.
 */
#include <AecBench.h>
#include "arrays.h"
#include "contrast.h"
#include "your_turn.h"

#define N 512u
static int16_t buf[N];

static void fill_bad(uint32_t bad_percent)       /* the same data on every run */
{
    uint32_t seed = 12345u;
    for (uint32_t i = 0; i < N; i++) {
        seed = seed * 1103515245u + 12345u;
        buf[i] = (int16_t)((seed >> 16) % 1000u);               /* a good sample: 0..999  */
        seed = seed * 1103515245u + 12345u;                     /* a second random number */
        if ((((seed >> 16) * 100u) >> 16) < bad_percent) buf[i] = -1;   /* 0..99: a bad sample */
    }
}

static void fill_repeats(uint32_t unused)        /* a slow sensor: each value 4 times */
{
    (void)unused;
    for (uint32_t i = 0; i < N; i++) buf[i] = (int16_t)(i / 4u);
}

static size_t run_keep(void)  { return keep_in_range(buf, N, 0, 999); }
static size_t run_shift(void) { return keep_in_range_shift(buf, N, 0, 999, 0); }
static size_t run_mine(void)  { return drop_repeats_mine(buf, N); }

static uint32_t measure(const char *label, size_t (*run)(void), void (*refill)(uint32_t), uint32_t arg)
{
    uint32_t best = UINT32_MAX;
    size_t kept = 0;
    for (int r = 0; r < 5; r++) {
        refill(arg);
        uint32_t t0 = micros();
        kept = run();
        uint32_t dt = micros() - t0;
        if (dt < best) best = dt;
    }
    g_sink = (uint32_t)kept;
    bench_print("  ");  bench_print(label);
    bench_print("  ");  bench_print_u32(best);
    bench_print(" us\tkept ");  bench_print_u32((uint32_t)kept);
    bench_println("");
    return best;
}

void lab_3_1(void)
{
    static const uint32_t bad[3] = { 10u, 50u, 90u };

    bench_println("Lab 3.1: filter 512 samples in place (microseconds, best of 5 runs)");
    for (int i = 0; i < 3; i++) {
        bench_print("bad samples: about ");  bench_print_u32(bad[i]);  bench_println(" %");
        uint32_t a = measure("write index     keep_in_range      ", run_keep,  fill_bad, bad[i]);
        uint32_t b = measure("erase by shift  keep_in_range_shift", run_shift, fill_bad, bad[i]);
        bench_print("  ratio shift / write index: about ");
        bench_print_u32(a ? (b + a / 2u) / a : 0u);
        bench_println("");
    }
    bench_println("Your turn: drop repeated readings (each value 4 times: 128 must be kept)");
    measure("yours           drop_repeats_mine  ", run_mine, fill_repeats, 0u);
    bench_println("Expected: the write index changes little with the ratio; the shift grows with it.");
}
