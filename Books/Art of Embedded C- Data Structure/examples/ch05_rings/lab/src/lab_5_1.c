/* Lab 5.1 (§5.2) — a ring buffer fed by a real interrupt.
 * Part a: the timer interrupt of AecBench plays the UART: it puts one byte every 87 us (115 200 baud). The main loop
 * reads every byte that is there, then does "other work" for D ms. Dropped bytes and the highest fill, for five D.
 * Part b: the ring with a shared count, under an interrupt every 20 us: the count drifts.
 * Your turn: the Arduino core's design, one slot empty: its capacity, its order, its cycles.
 */
#include <AecBench.h>
#include "rings.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

#define BYTES 10000u
static ring_t g_ring;
static volatile uint32_t g_seq, g_drops;
static ringc_t g_rc;
static volatile uint32_t g_rc_puts;

static void isr_uart(void)                         /* the producer: runs in the TC3 interrupt */
{
    if (g_seq >= BYTES) return;
    if (!rb_put(&g_ring, (uint8_t)g_seq)) g_drops++;
    g_seq++;
}

static void isr_shared(void) { if (rbc_put(&g_rc, 0x55u)) g_rc_puts++; }   /* part b: the producer of the weak ring */

static void busy_ms(uint32_t ms) { uint32_t t0 = micros(); while (micros() - t0 < ms * 1000u) { } }

static void run(uint32_t d_ms)
{
    rb_init(&g_ring);  g_seq = 0u;  g_drops = 0u;
    uint32_t max_fill = 0, got = 0, order = 0;
    uint8_t b, expect = 0;
    bench_timer_start(87u, isr_uart);
    while (g_seq < BYTES || rb_count(&g_ring) > 0u) {
        uint32_t fill = rb_count(&g_ring);          /* how full the ring was after the last "other work" */
        if (fill > max_fill) max_fill = fill;
        while (rb_get(&g_ring, &b)) { if (b != expect && g_drops == 0u) order++; expect = (uint8_t)(b + 1u); got++; }
        busy_ms(d_ms);                              /* the rest of the main loop */
    }
    bench_timer_stop();
    bench_print("  D = ");  bench_print_u32(d_ms);  bench_print(" ms\tdropped ");  bench_print_u32(g_drops);
    bench_print("\tmax fill ");  bench_print_u32(max_fill);  bench_print(" of 64\treceived ");
    bench_print_u32(got);  bench_println(order ? "  ORDER WRONG" : "");
}

void lab_5_1(void)
{
    bench_println("Lab 5.1a: 10 000 bytes at 115 200 baud (one byte every 87 us) into a ring of 64 bytes");
    static const uint32_t d[] = { 1u, 3u, 5u, 6u, 8u };
    for (unsigned i = 0; i < sizeof d / sizeof d[0]; i++) run(d[i]);

    bench_println("Lab 5.1b: a ring with a shared count, one interrupt every 20 us, for 1 s");
    rbc_init(&g_rc);  g_rc_puts = 0u;
    uint32_t gets = 0;  uint8_t b;
    bench_timer_start(20u, isr_shared);
    uint32_t t0 = millis();
    while (millis() - t0 < 1000u) if (rbc_get(&g_rc, &b, 0)) gets++;
    bench_timer_stop();
    uint32_t real = g_rc_puts - gets;              /* bytes that are really in the ring now */
    bench_print("  puts ");  bench_print_u32(g_rc_puts);  bench_print(", gets ");  bench_print_u32(gets);
    bench_print(": bytes in the ring ");  bench_print_u32(real);  bench_print(", count says ");
    bench_print_u32(g_rc.count);  bench_println(g_rc.count == real ? "  (no lost update this time: run it again)" : "  LOST UPDATES");

    bench_println("Your turn: one slot empty, 8-bit indices");
    static iring_t ir;  iring_init_mine(&ir);
    uint32_t cap = 0;  while (cap < 100u && iring_put_mine(&ir, (uint8_t)cap)) cap++;
    int ok = (cap == 63u);
    for (uint32_t i = 0; i < 63u && ok; i++) ok = iring_get_mine(&ir, &b) && b == (uint8_t)i;
    ok = ok && !iring_get_mine(&ir, &b);
    for (uint32_t i = 0; i < 1000u && ok; i++) ok = iring_put_mine(&ir, (uint8_t)i) && iring_get_mine(&ir, &b) && b == (uint8_t)i;
    bench_print("  capacity ");  bench_print_u32(cap);  bench_println(ok ? " of 64 slots, order right: correct" : "  WRONG (want 63, FIFO order across the wrap)");
    static ring_t r;
    BENCH("  rb_put + rb_get (counters)  ", { (void)rb_put(&r, 1u); (void)rb_get(&r, &b); });
    BENCH("  iring put + get (yours)     ", { (void)iring_put_mine(&ir, 1u); (void)iring_get_mine(&ir, &b); });
}
