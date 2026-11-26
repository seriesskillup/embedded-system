/* Lab 4.1 (§4.2) — a count with two writers, and with one.
 * The timer interrupt counts a "packet" every 10 us, for 1 s. Part a: the main loop takes the count and writes 0
 * (two writers). Part b: the main loop also increments the same counter (two writers, both read-modify-write).
 * Part c: one writer: the main loop keeps its own `last` and takes differences (cnt_since).
 * Your turn: the same difference for a 16-bit counter.
 */
#include <AecBench.h>
#include "shared.h"
#include "your_turn.h"
#include "labs.h"

static volatile uint32_t g_n, g_isr_count;
static cnt_t g_cnt;
static volatile uint16_t g_n16;

static void isr_count(void) { g_n++; g_isr_count++; cnt_isr_add(&g_cnt, 1u); g_n16++; }

void lab_4_1(void)
{
    uint32_t t0, sum;
    bench_println("Lab 4.1a: take the count and write 0 (two writers), 1 s, an interrupt every 10 us");
    g_n = 0; g_isr_count = 0; sum = 0;
    bench_timer_start(10u, isr_count);
    t0 = millis();
    while (millis() - t0 < 1000u) { uint32_t t = g_n; g_n = 0u; sum += t; }      /* ldr ... str: two writers */
    bench_timer_stop();
    sum += g_n;
    bench_print("  counted "); bench_print_u32(g_isr_count); bench_print(", reported "); bench_print_u32(sum);
    bench_print(", lost "); bench_print_u32(g_isr_count - sum); bench_println("");

    bench_println("Lab 4.1b: the main loop increments the same counter 1 000 000 times");
    g_n = 0; g_isr_count = 0;
    bench_timer_start(10u, isr_count);
    for (uint32_t i = 0; i < 1000000u; i++) g_n++;                               /* ldr, adds, str */
    bench_timer_stop();
    bench_print("  1 000 000 + "); bench_print_u32(g_isr_count); bench_print(" = "); bench_print_u32(1000000u + g_isr_count);
    bench_print(", the counter says "); bench_print_u32(g_n); bench_print(", lost "); bench_print_u32(1000000u + g_isr_count - g_n);
    bench_println("");

    bench_println("Lab 4.1c: one writer; the main loop takes differences (cnt_since)");
    uint32_t last = g_cnt.n; g_isr_count = 0; sum = 0;
    bench_timer_start(10u, isr_count);
    t0 = millis();
    while (millis() - t0 < 1000u) sum += cnt_since(&g_cnt, &last);
    bench_timer_stop();
    sum += cnt_since(&g_cnt, &last);
    bench_print("  counted "); bench_print_u32(g_isr_count); bench_print(", reported "); bench_print_u32(sum);
    bench_print(", lost "); bench_print_u32(g_isr_count - sum); bench_println("");
    BENCH("  cnt_since                  ", { g_sink = cnt_since(&g_cnt, &last); });

    bench_println("Your turn: a 16-bit counter, 1 s (it wraps every 655 ms)");
    uint16_t l16 = g_n16; g_isr_count = 0; sum = 0;
    bench_timer_start(10u, isr_count);
    t0 = millis();
    while (millis() - t0 < 1000u) { sum += cnt16_since_mine(&g_n16, &l16); delayMicroseconds(300); }
    bench_timer_stop();
    sum += cnt16_since_mine(&g_n16, &l16);
    bench_print("  counted "); bench_print_u32(g_isr_count); bench_print(", reported "); bench_print_u32(sum);
    bench_println(sum == g_isr_count ? ": correct" : ": WRONG (the difference must be taken modulo 65 536)");
}
