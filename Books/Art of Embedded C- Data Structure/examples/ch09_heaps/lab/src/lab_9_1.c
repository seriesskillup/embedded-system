/* Lab 9.1 (§9.2) — timers under load: a sorted array and a heap.
 * For 8 and for 32 timers: the cycles of one add and of one remove, in the sorted array (contrast.c) and in the
 * heap (Listing 9.1). The new deadline is either the latest (the cheap case) or the earliest (the worst case).
 * Each measured run starts from the same copy, so the lab measures the copy alone and subtracts it.
 * Then your heapify.
 */
#include <AecBench.h>
#include "heap.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

static tsorted_t s0, s1;
static theap_t   h0, h1;

static void row(const char *label, uint32_t mn, uint32_t mx, uint32_t copy)
{
    bench_print_row(label, mn > copy ? mn - copy : 0u, mx > copy ? mx - copy : 0u);
}

static void fill(uint8_t n, uint32_t *seed)
{
    s0.n = 0; h0.n = 0; uint32_t mv = 0, sw = 0;
    for (uint8_t i = 0; i < n; i++) {
        tmr_t t = { 1000u + lab_rand(seed) % 100000u, i };
        (void)sorted_push(&s0, t, &mv); (void)heap_push_count(&h0, t, &sw);
    }
}

void lab_9_1(void)
{
    bench_println("Lab 9.1: timers under load (cycles; the copy of the array is subtracted)");
    uint32_t seed = 91u, mn, mx, cs, ch, mv, sw;
    tmr_t out;
    static const uint8_t sizes[2] = { 8u, 32u };
    for (int k = 0; k < 2; k++) {
        uint8_t n = sizes[k];
        fill((uint8_t)(n - 1u), &seed);               /* n - 1 timers: the add makes n */
        bench_print("  "); bench_print_u32(n); bench_println(" timers:");
        AEC_MEASURE(cs, mx, s1 = s0); AEC_MEASURE(ch, mx, h1 = h0);
        tmr_t late = { 0x7FFFFFFFu, 99u }, early = { 0u, 99u };
        AEC_MEASURE(mn, mx, { s1 = s0; mv = 0; g_sink = sorted_push(&s1, late, &mv); });   row("    add, latest:   sorted array ", mn, mx, cs);
        AEC_MEASURE(mn, mx, { h1 = h0; g_sink = heap_push(&h1, late); });                 row("    add, latest:   heap         ", mn, mx, ch);
        AEC_MEASURE(mn, mx, { s1 = s0; mv = 0; g_sink = sorted_push(&s1, early, &mv); });  row("    add, earliest: sorted array ", mn, mx, cs);
        AEC_MEASURE(mn, mx, { h1 = h0; g_sink = heap_push(&h1, early); });                row("    add, earliest: heap         ", mn, mx, ch);
        fill(n, &seed);
        AEC_MEASURE(mn, mx, { s1 = s0; mv = 0; g_sink = sorted_pop(&s1, &out, &mv); });   row("    remove first:  sorted array ", mn, mx, cs);
        AEC_MEASURE(mn, mx, { h1 = h0; g_sink = heap_pop(&h1, &out); });                  row("    remove first:  heap         ", mn, mx, ch);
        (void)sw;
    }

    bench_println("Your turn: heapify 32 timers (valid heap? cycles yours / the book's)");
    fill(32u, &seed);
    theap_t raw = h0;                                  /* any order will do: shuffle the heap's array */
    for (uint8_t i = 31u; i > 0u; i--) { uint8_t j = (uint8_t)(lab_rand(&seed) % (i + 1u)); tmr_t x = raw.a[i]; raw.a[i] = raw.a[j]; raw.a[j] = x; }
    h1 = raw; yt_heapify(&h1);
    bool ok = true;
    for (uint8_t i = 1; i < h1.n; i++) if (tmr_before(h1.a[i].deadline, h1.a[(i - 1u) / 2u].deadline)) ok = false;
    bench_print("  your heap is "); bench_println(ok ? "valid" : "NOT a heap");
    AEC_MEASURE(ch, mx, h1 = raw);
    AEC_MEASURE(mn, mx, { h1 = raw; yt_heapify(&h1); });  row("  yt_heapify                   ", mn, mx, ch);
    AEC_MEASURE(mn, mx, { h1 = raw; heapify(&h1); });     row("  heapify (book)               ", mn, mx, ch);
    AEC_MEASURE(mn, mx, { h1.n = 0; for (uint8_t i = 0; i < 32u; i++) g_sink = heap_push(&h1, raw.a[i]); });
    bench_print_row("  32 x heap_push (for scale)   ", mn, mx);
}
