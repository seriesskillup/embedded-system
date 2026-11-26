/* Lab 9.2 (§9.3) — cancel a timer: search the array, or read its position.
 * 32 running timers. The cycles of one cancel in a plain heap, which first searches the array for the timer's id
 * (heap_cancel_scan, contrast.c), and in the heap with a position table (iheap_cancel, Listing 9.2), for the timer at
 * the end of the array (the longest search) and for the one at index 0. Each run starts from the same copy, so the
 * lab measures the copy alone and subtracts it. Then your change of a deadline.
 */
#include <AecBench.h>
#include "heap.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

static theap_t h0, h1;
static iheap_t q0, q1;

static void row(const char *label, uint32_t mn, uint32_t mx, uint32_t copy)
{
    bench_print_row(label, mn > copy ? mn - copy : 0u, mx > copy ? mx - copy : 0u);
}

static bool valid(const iheap_t *q)
{
    for (uint8_t i = 1; i < q->h.n; i++) if (tmr_before(q->h.a[i].deadline, q->h.a[(i - 1u) / 2u].deadline)) return false;
    for (uint8_t i = 0; i < q->h.n; i++) if (q->pos[q->h.a[i].id] != i) return false;
    return true;
}

void lab_9_2(void)
{
    bench_println("Lab 9.2: cancel one of 32 timers (cycles; the copy is subtracted)");
    uint32_t seed = 92u, mn, mx, cs, ci, c = 0, sw = 0;
    h0.n = 0; iheap_init(&q0);
    for (uint8_t i = 0; i < 32u; i++) { uint32_t d = 1000u + lab_rand(&seed) % 100000u; (void)heap_push(&h0, (tmr_t){ d, i }); (void)iheap_start(&q0, i, d); }
    uint8_t last = h0.a[31].id, first = h0.a[0].id;
    AEC_MEASURE(cs, mx, h1 = h0); AEC_MEASURE(ci, mx, q1 = q0);
    AEC_MEASURE(mn, mx, { h1 = h0; g_sink = heap_cancel_scan(&h1, last, &c, &sw); });  row("  search, the last in the array  ", mn, mx, cs);
    AEC_MEASURE(mn, mx, { q1 = q0; g_sink = iheap_cancel(&q1, last); });               row("  pos[], the same timer          ", mn, mx, ci);
    AEC_MEASURE(mn, mx, { h1 = h0; g_sink = heap_cancel_scan(&h1, first, &c, &sw); }); row("  search, the first (index 0)    ", mn, mx, cs);
    AEC_MEASURE(mn, mx, { q1 = q0; g_sink = iheap_cancel(&q1, first); });              row("  pos[], the same timer          ", mn, mx, ci);

    bench_println("Your turn: change the deadline of a running timer (valid? cycles)");
    q1 = q0; uint8_t id = q0.h.a[20].id;
    bool ok = yt_change(&q1, id, 500u) && valid(&q1) && q1.h.a[0].id == id && q1.h.a[0].deadline == 500u;   /* earlier: it climbs to the root */
    q1 = q0; ok = ok && yt_change(&q1, first, 0x7FFFFFF0u) && valid(&q1) && q1.h.a[q1.pos[first]].deadline == 0x7FFFFFF0u;   /* later: it sinks */
    q1 = q0; ok = ok && !yt_change(&q1, 40u, 10u);                                                                 /* no such id */
    bench_println(ok ? "  yt_change: correct" : "  yt_change: WRONG");
    AEC_MEASURE(mn, mx, { q1 = q0; g_sink = yt_change(&q1, id, 500u); });            row("  yt_change, to the root         ", mn, mx, ci);
    AEC_MEASURE(mn, mx, { q1 = q0; g_sink = iheap_start(&q1, id, 500u); });          row("  iheap_start (cancel + add)     ", mn, mx, ci);
}
