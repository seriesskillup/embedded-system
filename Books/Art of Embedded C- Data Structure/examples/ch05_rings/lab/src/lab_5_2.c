/* Lab 5.2 (§5.3) — the event log: drop or overwrite, and the cost of the critical section.
 * Part a: 100 events into 16 slots, nobody reads: which events does each policy keep?
 * Part b: the interrupt writes an event every 30 us; the main loop reads the log, with and without the critical
 *         section, for 1 s: records out of order.
 * Part c: the cycles of ev_put and ev_get (interrupts are off for most of them).
 * Your turn: the newest k records, oldest first.
 */
#include <AecBench.h>
#include "rings.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

static evlog_t g_log;
static volatile uint16_t g_seq;
static void isr_event(void) { ev_t e = { 0u, 1u, 0u, g_seq }; g_seq = (uint16_t)(g_seq + 1u); (void)ev_put(&g_log, &e); }

static void race(int with_crit)
{
    ev_init(&g_log, EV_OVERWRITE);  g_seq = 0u;
    uint32_t gets = 0, back = 0;  uint16_t last = 0;  ev_t e;
    bench_timer_start(30u, isr_event);
    uint32_t t0 = millis();
    while (millis() - t0 < 1000u) {
        bool ok = with_crit ? ev_get(&g_log, &e) : ev_get_nocrit(&g_log, &e, 0);
        if (!ok) continue;
        if (gets > 0u && (int16_t)(e.arg - last) <= 0) back++;      /* a record older than the last one, or the same */
        last = e.arg;  gets++;
        for (volatile int k = 0; k < 40; k++) { }                    /* a little work per record */
    }
    bench_timer_stop();
    bench_print(with_crit ? "  with the critical section:    " : "  without it (ev_get_nocrit):  ");
    bench_print_u32(gets);  bench_print(" records read, ");  bench_print_u32(g_log.lost);
    bench_print(" overwritten, ");  bench_print_u32(back);  bench_println(" out of order");
}

void lab_5_2(void)
{
    bench_println("Lab 5.2a: 100 events into 16 slots, nobody reads");
    static evlog_t a, o;  ev_t x, e;
    ev_init(&a, EV_DROP_NEW);  ev_init(&o, EV_OVERWRITE);
    for (uint16_t i = 0; i < 100u; i++) { x = (ev_t){ i, 1u, 0u, i }; (void)ev_put(&a, &x); (void)ev_put(&o, &x); }
    (void)ev_get(&a, &e);  bench_print("  drop-new:  first kept ");  bench_print_u32(e.arg);  bench_print(", lost ");  bench_print_u32(a.lost);  bench_println("");
    (void)ev_get(&o, &e);  bench_print("  overwrite: first kept ");  bench_print_u32(e.arg);  bench_print(", lost ");  bench_print_u32(o.lost);  bench_println("");

    bench_println("Lab 5.2b: an event every 30 us from the interrupt, 1 s");
    race(1);
    race(0);

    bench_println("Lab 5.2c: cycles (interrupts are off inside)");
    static evlog_t c;  ev_init(&c, EV_OVERWRITE);
    BENCH("  ev_put                 ", { (void)ev_put(&c, &x); });
    BENCH("  ev_get                 ", { (void)ev_get(&c, &e); });

    bench_println("Your turn: the newest 5 records, oldest first");
    static evlog_t y;  ev_init(&y, EV_OVERWRITE);  ev_t out[EV_N];
    int ok = (ev_newest_mine(&y, 5u, out) == 0u);
    for (uint16_t i = 0; i < 3u; i++) { x = (ev_t){ i, 1u, 0u, i }; (void)ev_put(&y, &x); }
    ok = ok && ev_newest_mine(&y, 5u, out) == 3u && out[0].arg == 0u && out[2].arg == 2u;
    for (uint16_t i = 3; i < 40u; i++) { x = (ev_t){ i, 1u, 0u, i }; (void)ev_put(&y, &x); }
    ok = ok && ev_newest_mine(&y, 5u, out) == 5u && out[0].arg == 35u && out[4].arg == 39u && ev_count(&y) == EV_N;
    bench_println(ok ? "  35 36 37 38 39: correct" : "  WRONG (want 35 36 37 38 39, and the log unchanged)");
}
