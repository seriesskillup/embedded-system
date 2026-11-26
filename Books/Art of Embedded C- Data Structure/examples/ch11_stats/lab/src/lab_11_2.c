/* Lab 11.2 (§11.3) — the driest reading of the last hour.
 * 1000 minutes of a slowly drifting field; each minute brings the lowest moisture of that minute (raw 12-bit).
 * The last 64 minutes are kept twice: in a plain ring and in a segment tree of 64 leaves used as a ring.
 * After every minute: the minimum of the last 60 minutes by a rescan of the ring and by the segment tree; they must
 * agree. Then the cycles of one new minute and of one question, both ways, for a window of 60 and of 15 minutes.
 * Then your window function.
 */
#include <AecBench.h>
#include "stats.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

static segmin_t s;
static uint16_t ring[SEG_N];

static uint16_t tree_window(uint16_t next, uint16_t m)      /* the book's: one range, or two when it wraps */
{
    uint16_t lo = (uint16_t)((next + SEG_N - m) % SEG_N);
    if (lo < next) return seg_min(&s, lo, next);
    uint16_t a = seg_min(&s, lo, SEG_N), b = next ? seg_min(&s, 0, next) : SEG_NONE;
    return a < b ? a : b;
}

void lab_11_2(void)
{
    bench_println("Lab 11.2: the driest reading of the last hour (64 minutes kept)");
    uint32_t seed = 112u, differ = 0, r = 0; uint16_t next = 0; int32_t level = 1700;
    seg_init(&s); for (uint16_t i = 0; i < SEG_N; i++) ring[i] = SEG_NONE;
    for (int m = 0; m < 1000; m++) {
        level += (int32_t)(lab_rand(&seed) % 41u) - 20; if (level < 600) level = 600; if (level > 3000) level = 3000;
        uint16_t v = (uint16_t)(level - (int32_t)(lab_rand(&seed) % 200u));     /* the lowest node of this minute */
        ring[next] = v; seg_set(&s, next, v); next = (uint16_t)((next + 1u) % SEG_N);
        if (ring_min_rescan(ring, SEG_N, next, 60u, &r) != tree_window(next, 60u)) differ++;
    }
    bench_print("  1000 minutes: the two answers differed "); bench_print_u32(differ); bench_println(" times");
    bench_print("  driest of the last 60 minutes now: raw "); bench_print_u32(tree_window(next, 60u)); bench_println("");

    uint32_t mn, mx;
    bench_println("One operation (cycles):");
    AEC_MEASURE(mn, mx, { ring[5] = 1500u; });                                        bench_print_row("  new minute, ring             ", mn, mx);
    AEC_MEASURE(mn, mx, seg_set(&s, 5u, 1500u));                                      bench_print_row("  new minute, segment tree     ", mn, mx);
    AEC_MEASURE(mn, mx, g_sink = ring_min_rescan(ring, SEG_N, next, 60u, &r));        bench_print_row("  last 60 minutes, rescan      ", mn, mx);
    AEC_MEASURE(mn, mx, g_sink = tree_window(next, 60u));                             bench_print_row("  last 60 minutes, tree        ", mn, mx);
    AEC_MEASURE(mn, mx, g_sink = ring_min_rescan(ring, SEG_N, next, 15u, &r));        bench_print_row("  last 15 minutes, rescan      ", mn, mx);
    AEC_MEASURE(mn, mx, g_sink = tree_window(next, 15u));                             bench_print_row("  last 15 minutes, tree        ", mn, mx);

    bench_println("Your turn: the last m minutes, for 4 positions of the ring (yours / the book's)");
    static const uint16_t ms[3] = { 1u, 15u, 60u };
    static const uint16_t nx[4] = { 0u, 10u, 59u, 63u };
    for (int a = 0; a < 4; a++) for (int b = 0; b < 3; b++) {
        bench_print("  next "); bench_print_u32(nx[a]); bench_print(", m "); bench_print_u32(ms[b]); bench_print(": ");
        bench_print_u32(yt_window_min(&s, nx[a], ms[b])); bench_print(" / "); bench_print_u32(tree_window(nx[a], ms[b])); bench_println("");
    }
}
