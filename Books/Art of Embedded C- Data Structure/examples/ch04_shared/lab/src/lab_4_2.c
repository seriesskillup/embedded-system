/* Lab 4.2 (§4.3) — a torn 64-bit read.
 * The timer interrupt adds 2^24 to the low word every 5 us, so the low word wraps every 256 interrupts (1.3 ms)
 * and the high word changes often. The main loop reads the 64-bit value 200 000 times with each method and counts
 * the reads that are torn (smaller than the read before, or more than 2^32 ahead of it).
 * Part b: the cycles of one read. Your turn: extend a 32-bit clock in the main loop.
 */
#include <AecBench.h>
#include "shared.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

static ms64_t g_t;
static void isr_fast(void)                         /* like ms64_isr_tick, with a step of 2^24 */
{
    uint32_t lo = g_t.lo + 0x01000000u;
    g_t.lo = lo;
    if (lo == 0u) g_t.hi = g_t.hi + 1u;
}

static void run(int how, const char *label)
{
    g_t.lo = 0u; g_t.hi = 0u;
    uint64_t prev = 0; uint32_t torn = 0;
    bench_timer_start(5u, isr_fast);
    for (uint32_t i = 0; i < 200000u; i++) {
        uint64_t v = how == 0 ? ms64_read_plain(&g_t) : how == 1 ? ms64_read_crit(&g_t) : ms64_read(&g_t);
        if (v < prev || v - prev > 0x100000000ull) torn++;
        prev = v;
    }
    bench_timer_stop();
    bench_print(label); bench_print_u32(torn); bench_println(" torn reads of 200 000");
}

void lab_4_2(void)
{
    bench_println("Lab 4.2a: 200 000 reads of a 64-bit value that an interrupt changes every 5 us");
    run(0, "  plain (lo, then hi):  ");
    run(1, "  critical section:     ");
    run(2, "  hi, lo, hi again:     ");

    bench_println("Lab 4.2b: one read (cycles), no interrupt running");
    BENCH("  plain                ", { g_sink = (uint32_t)ms64_read_plain(&g_t); });
    BENCH("  critical section     ", { g_sink = (uint32_t)ms64_read_crit(&g_t); });
    BENCH("  hi, lo, hi again     ", { g_sink = (uint32_t)ms64_read(&g_t); });

    bench_println("Your turn: extend a 32-bit clock across its wrap");
    static ext_t e; e.last = 0; e.hi = 0;
    static const uint32_t seq[] = { 5u, 0x7FFFFFFFu, 0xFFFFFFF0u, 3u, 0x80000000u, 0xFFFFFFFFu, 0u, 9u };
    static const uint64_t want[] = { 5u, 0x7FFFFFFFu, 0xFFFFFFF0u, 0x100000003ull, 0x180000000ull, 0x1FFFFFFFFull, 0x200000000ull, 0x200000009ull };
    int ok = 1;
    for (unsigned i = 0; i < 8u; i++) ok = ok && ext_now_mine(&e, seq[i]) == want[i];
    bench_println(ok ? "  8 readings across two wraps: correct" : "  WRONG (want +2^32 at every wrap of the 32-bit clock)");
    BENCH("  ext_now_mine         ", { g_sink = (uint32_t)ext_now_mine(&e, millis()); });
}
