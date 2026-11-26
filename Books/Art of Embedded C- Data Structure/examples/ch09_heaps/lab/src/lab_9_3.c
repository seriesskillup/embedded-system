/* Lab 9.3 (§9.4) — one tick of a timer wheel.
 * A wheel of 8 slots with 32 timers of 1 to 200 ticks: the cycles of one tick (min and max over 100 ticks that start
 * from the same copy), and the work of one tick of the heap for the same 32 timers (a peek, usually nothing due).
 * Then your function that finds when the next timer of the wheel fires: the question a wheel answers badly.
 */
#include <AecBench.h>
#include "heap.h"
#include "your_turn.h"
#include "labs.h"

static wheel_t w0, w1;
static theap_t h0;

void lab_9_3(void)
{
    bench_println("Lab 9.3: one tick of a wheel of 8 slots, 32 timers of 1..200 ticks");
    uint32_t seed = 93u, mn, mx, cs;
    wheel_init(&w0); h0.n = 0;
    for (uint8_t i = 0; i < 32u; i++) { uint32_t d = 1u + lab_rand(&seed) % 200u; (void)wheel_add(&w0, d, i); (void)heap_push(&h0, (tmr_t){ w0.now + d, i }); }
    uint8_t fired[32];
    AEC_MEASURE(cs, mx, w1 = w0);
    uint32_t lo = 0xFFFFFFFFu, hi = 0;
    w1 = w0;
    for (int t = 0; t < 200; t++) {                    /* 200 ticks in a row: each one measured once */
        wheel_t w2 = w1;
        AEC_MEASURE(mn, mx, { w2 = w1; g_sink = (uint32_t)wheel_tick(&w2, fired, 32u); });
        mn = mn > cs ? mn - cs : 0u; mx = mx > cs ? mx - cs : 0u;
        if (mn < lo) lo = mn;
        if (mx > hi) hi = mx;
        (void)wheel_tick(&w1, fired, 32u);
    }
    bench_print_row("  one tick of the wheel (200 ticks)", lo, hi);
    AEC_MEASURE(mn, mx, { const tmr_t *p = heap_peek(&h0); g_sink = (p != NULL && !tmr_before(5u, p->deadline)); });
    bench_print_row("  the heap: is a[0] due? (a peek) ", mn, mx);

    bench_println("Your turn: ticks until the next timer of the wheel fires");
    uint32_t best = 0xFFFFFFFFu;
    for (uint8_t i = 0; i < h0.n; i++) { uint32_t d = h0.a[i].deadline - w0.now; if (d < best) best = d; }
    uint32_t yours = yt_wheel_next(&w0);
    bench_print("  yours "); bench_print_u32(yours); bench_print(", the heap's a[0] "); bench_print_u32(best);
    bench_println(yours == best ? "   correct" : "   WRONG");
    AEC_MEASURE(mn, mx, g_sink = yt_wheel_next(&w0));
    bench_print_row("  yt_wheel_next                    ", mn, mx);
}
