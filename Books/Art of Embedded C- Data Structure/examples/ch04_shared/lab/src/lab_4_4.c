/* Lab 4.4 (§4.5) — a flag the compiler reads once.
 * Part a: the timer interrupt sets two flags after 200 us, one volatile and one not. The main loop waits for each
 * with a bounded loop of 1 000 000 passes and prints the passes it made: a loop that never saw the flag makes them all.
 * Part b: the cost of volatile: the sum of 64 values, from a volatile array and from a plain one.
 * Part c: the mailbox of §4.5: a packet every 50 us for 1 s; every packet taken is checked.
 * Your turn: a mailbox of two slots.
 */
#include <AecBench.h>
#include <string.h>
#include "shared.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

static volatile uint32_t g_ticks;
static void isr_set(void) { if (++g_ticks == 4u) { g_flag_plain = 1u; g_flag_vol = 1u; } }   /* after 4 x 50 us */

static mail_t g_m; static mail2_t g_m2; static volatile uint32_t g_sent;
static void make(uint8_t *p, uint8_t *n) { *n = (uint8_t)(g_sent % 31u + 1u); memset(p, (int)(g_sent & 0xFFu), *n); }
static void isr_mail(void)  { uint8_t p[MAIL_MAX], n; make(p, &n); (void)mail_isr_put(&g_m, p, n); g_sent++; }
static void isr_mail2(void) { uint8_t p[MAIL_MAX], n; make(p, &n); (void)mail2_isr_put_mine(&g_m2, p, n); g_sent++; }

static volatile uint16_t g_va[64];
static uint16_t g_pa[64];

static void mailbox(int two)
{
    memset(&g_m, 0, sizeof g_m); memset(&g_m2, 0, sizeof g_m2); g_sent = 0;
    uint32_t taken = 0, broken = 0, order = 0; uint8_t out[MAIL_MAX], expect = 0;
    bench_timer_start(50u, two ? isr_mail2 : isr_mail);
    uint32_t t0 = millis();
    while (millis() - t0 < 1000u) {
        uint8_t n = two ? mail2_take_mine(&g_m2, out) : mail_take(&g_m, out);
        if (n == 0u) continue;
        taken++;
        for (uint8_t j = 1; j < n; j++) if (out[j] != out[0]) { broken++; break; }
        if ((uint8_t)(out[0] - expect) >= 128u) order++;              /* an older packet after a newer one */
        expect = (uint8_t)(out[0] + 1u);
        delayMicroseconds(40);                                       /* the main loop has other work too */
    }
    bench_timer_stop();
    uint32_t lost = two ? g_m2.slot[0].lost + g_m2.slot[1].lost : g_m.lost;
    bench_print("  sent "); bench_print_u32(g_sent); bench_print(", taken "); bench_print_u32(taken);
    bench_print(", lost "); bench_print_u32(lost); bench_print(", broken "); bench_print_u32(broken);
    bench_print(", out of order "); bench_print_u32(order); bench_println("");
}

void lab_4_4(void)
{
    bench_println("Lab 4.4a: wait for a flag that the interrupt sets after 200 us (at most 1 000 000 passes)");
    g_flag_plain = 0; g_flag_vol = 0; g_ticks = 0;
    bench_timer_start(50u, isr_set);
    uint32_t a = spin_volatile(1000000u);
    bench_timer_stop();
    g_flag_plain = 0; g_flag_vol = 0; g_ticks = 0;
    bench_timer_start(50u, isr_set);
    uint32_t b = spin_plain(1000000u);
    bench_timer_stop();
    bench_print("  volatile flag:  "); bench_print_u32(a); bench_println(" passes");
    bench_print("  plain flag:     "); bench_print_u32(b); bench_println(b == 1000000u ? " passes: it never saw the flag" : " passes");

    bench_println("Lab 4.4b: the sum of 64 values (cycles)");
    BENCH("  volatile array       ", { uint32_t s = 0; for (int i = 0; i < 64; i++) s += g_va[i]; g_sink = s; });
    BENCH("  plain array          ", { uint32_t s = 0; for (int i = 0; i < 64; i++) s += g_pa[i]; g_sink = s; });

    bench_println("Lab 4.4c: the mailbox, a packet every 50 us, 1 s; the main loop works 40 us per packet");
    mailbox(0);
    bench_println("Your turn: a mailbox of two slots");
    mailbox(1);
}
