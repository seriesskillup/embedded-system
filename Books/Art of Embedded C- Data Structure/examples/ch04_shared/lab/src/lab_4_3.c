/* Lab 4.3 (§4.4) — a record copied while it changes.
 * The timer interrupt "receives" a packet every 7 us and updates the four counters of rxstat_t (packet k: 20 bytes,
 * a CRC error when k % 3 == 0, time 10 k). The main loop copies the record 100 000 times with each method and counts
 * the copies that do not fit together. Part b: the cycles of each copy, and how long interrupts stay off.
 * Your turn: copy until two copies agree.
 */
#include <AecBench.h>
#include <string.h>
#include "shared.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

static rxstat_t g_s;
static rxseq_t g_q;
static void isr_packet(void) { uint32_t k = g_s.packets + 1u; rxstat_isr_packet(&g_s, 20u, k % 3u != 0u, 10u * k); }
static void isr_seq(void) { uint32_t k = g_q.s.packets + 1u; rxseq_isr_packet(&g_q, 20u, k % 3u != 0u, 10u * k); }
static int consistent(const rxstat_t *c)
{
    return c->bytes == 20u * c->packets && c->crc_err == c->packets / 3u && c->last_ms == 10u * c->packets;
}

static void run(int how, const char *label)
{
    memset(&g_s, 0, sizeof g_s); memset(&g_q, 0, sizeof g_q);
    uint32_t bad = 0, retries = 0;
    bench_timer_start(7u, how == 2 ? isr_seq : isr_packet);
    for (uint32_t i = 0; i < 100000u; i++) {
        rxstat_t c;
        if (how == 0) rxstat_copy_plain(&g_s, &c);
        else if (how == 1) rxstat_copy(&g_s, &c);
        else if (how == 2) retries += rxseq_copy(&g_q, &c);
        else rxstat_copy_twice_mine(&g_s, &c);
        bad += !consistent(&c);
    }
    bench_timer_stop();
    bench_print(label); bench_print_u32(bad); bench_print(" of 100 000 do not fit");
    if (how == 2) { bench_print(" ("); bench_print_u32(retries); bench_print(" retries)"); }
    bench_println("");
}

void lab_4_3(void)
{
    bench_println("Lab 4.3a: 100 000 copies of a record that an interrupt changes every 7 us");
    run(0, "  no protection:       ");
    run(1, "  critical section:    ");
    run(2, "  sequence counter:    ");
    bench_println("Lab 4.3b: one copy (cycles); for the critical section, this is how long interrupts are off");
    rxstat_t c;
    BENCH("  no protection        ", { rxstat_copy_plain(&g_s, &c); });
    BENCH("  critical section     ", { rxstat_copy(&g_s, &c); });
    BENCH("  sequence counter     ", { (void)rxseq_copy(&g_q, &c); });
    bench_println("Your turn: copy until two copies agree");
    run(3, "  yours:               ");
    BENCH("  yours                ", { rxstat_copy_twice_mine(&g_s, &c); });
}
