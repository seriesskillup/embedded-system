/* Chapter 4 — the numbers of the design-choice tables, with the interrupt fired by the host model.
 * gcc -std=c17 -Wall -Wextra -O2 -pthread test_contrast.c contrast.c shared.c irq_model.c -o tc && ./tc
 * (-O2 matters for the last line: it shows what the compiler does with a flag that is not volatile.)
 */
#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "contrast.h"

static volatile uint32_t g_n;            /* §4.2: the packet count, two writers */
static cnt_t g_cnt;                      /* §4.2: one writer */
static void isr_both(void) { g_n++; cnt_isr_add(&g_cnt, 1u); }

static ms64_t g_t;
static void isr_tick(void) { ms64_isr_tick(&g_t); }

static rxstat_t g_s; static rxseq_t g_q;
static void isr_packet(void) { uint32_t k = g_s.packets + 1u; rxstat_isr_packet(&g_s, 20u, k % 3u != 0u, 10u * k); }
static void isr_seq(void) { uint32_t k = g_q.s.packets + 1u; rxseq_isr_packet(&g_q, 20u, k % 3u != 0u, 10u * k); }
static bool consistent(const rxstat_t *c)
{
    return c->bytes == 20u * c->packets && c->crc_err == c->packets / 3u && c->last_ms == 10u * c->packets;
}

/* §4.5: another thread plays the interrupt: it sets both flags after 2 ms */
static void *setter(void *a) { (void)a; struct timespec d = { 0, 2000000 }; nanosleep(&d, 0); *(volatile uint8_t *)&g_flag_plain = 1u; g_flag_vol = 1u; return 0; }

int main(void)
{
    /* §4.2 — 1 000 periods; the main loop's take is 2 points long, its other work 5 points; an interrupt every 7 points */
    {
        g_n = 0; g_cnt.n = 0; uint32_t last = 0, sum_plain = 0, sum_since = 0;
        irq_model_reset(isr_both, 1u, 7u);
        for (int p = 0; p < 1000; p++) {
            for (int w = 0; w < 5; w++) PREEMPT();
            sum_plain += cnt_take_reset_plain(&g_n);
            sum_since += cnt_since(&g_cnt, &last);
        }
        printf("4.2 counted by the interrupt %u: take-and-reset reports %u (lost %u), one writer reports %u (lost %u)\n",
               g_irq.fired, sum_plain + g_n, g_irq.fired - sum_plain - g_n, sum_since + cnt_since(&g_cnt, &last), 0u);
        /* the exact trace of Table 4.4: the interrupt between the load and the store */
        g_n = 41u; irq_model_reset(isr_both, 1u, 0u);
        uint32_t t = cnt_take_reset_plain(&g_n);
        printf("4.2 trace: took %u, the interrupt counted packet 42, count after the reset %u\n", t, g_n);
        /* the same take with a critical section */
        g_n = 0; uint32_t sum_crit = 0; irq_model_reset(isr_both, 1u, 7u);
        for (int p = 0; p < 1000; p++) { for (int w = 0; w < 5; w++) PREEMPT(); sum_crit += cnt_take_reset_crit(&g_n); }
        printf("4.2 take-and-reset in a critical section: counted %u, reports %u\n", g_irq.fired, sum_crit + g_n);
        /* both contexts increment: the main loop's load-add-store */
        g_n = 0; irq_model_reset(isr_both, 1u, 7u);
        for (int i = 0; i < 1000; i++) { for (int w = 0; w < 3; w++) PREEMPT(); cnt_isr_inc_split(&g_n); }
        printf("4.2 both increment: main 1000 + interrupt %u = %u, count says %u\n", g_irq.fired, 1000u + g_irq.fired, g_n);
    }

    /* §4.3 — 64 reads near the wrap of lo, a tick at every point (first = 1..2): how many reads are torn */
    {
        uint32_t torn_plain = 0, torn_crit = 0, torn_hlh = 0, reads = 0; uint64_t bad = 0;
        for (int which = 0; which < 3; which++)
            for (uint32_t first = 1; first <= 2; first++) {
                g_t.lo = 0xFFFFFFF0u; g_t.hi = 7u;
                irq_model_reset(isr_tick, first, 2u);
                for (int i = 0; i < 64; i++) {
                    uint64_t before = ((uint64_t)g_t.hi << 32) | g_t.lo;
                    uint64_t v = which == 0 ? ms64_read_plain(&g_t) : which == 1 ? ms64_read_crit(&g_t) : ms64_read(&g_t);
                    uint64_t after = ((uint64_t)g_t.hi << 32) | g_t.lo;
                    bool torn = v < before || v > after;
                    if (which == 0) { torn_plain += torn; reads++; if (torn) bad = v - before; }
                    else if (which == 1) torn_crit += torn; else torn_hlh += torn;
                }
            }
        printf("4.3 %u reads across the wrap: plain lo-then-hi %u torn (%llu ms ahead = %.1f days), critical section %u, hi-lo-hi %u\n",
               reads, torn_plain, (unsigned long long)bad, (double)bad / 86400000.0, torn_crit, torn_hlh);
        g_t.lo = 0xFFFFFFFFu; g_t.hi = 0u; irq_model_reset(isr_tick, 1u, 0u);
        uint64_t v = ms64_read_plain(&g_t);
        printf("4.3 trace: hi:lo = 0:0xFFFFFFFF, a tick between the loads: read 0x%llx\n", (unsigned long long)v);
    }

    /* §4.4 — 1 000 copies with 2 points of other work before each; an interrupt every 4 points */
    {
        uint32_t bad_plain = 0, bad_crit = 0, bad_seq = 0, retries = 0, copies = 0;
        {
            memset(&g_s, 0, sizeof g_s);
            irq_model_reset(isr_packet, 1u, 4u);
            for (int i = 0; i < 1000; i++) { rxstat_t c; PREEMPT(); PREEMPT(); rxstat_copy_plain(&g_s, &c); bad_plain += !consistent(&c); copies++; }
            memset(&g_s, 0, sizeof g_s);
            irq_model_reset(isr_packet, 1u, 4u);
            for (int i = 0; i < 1000; i++) { rxstat_t c; PREEMPT(); PREEMPT(); rxstat_copy(&g_s, &c); bad_crit += !consistent(&c); }
            memset(&g_q, 0, sizeof g_q);
            irq_model_reset(isr_seq, 1u, 4u);
            for (int i = 0; i < 1000; i++) { rxstat_t c; PREEMPT(); PREEMPT(); retries += rxseq_copy(&g_q, &c); bad_seq += !consistent(&c); }
        }
        printf("4.4 %u copies, an interrupt every 4 points: no protection %u inconsistent, critical section %u, sequence counter %u (%u retries)\n",
               copies, bad_plain, bad_crit, bad_seq, retries);
    }

    /* §4.5 — another thread sets the flag after 2 ms */
    {
        pthread_t th; uint32_t a, b;
        g_flag_plain = 0; g_flag_vol = 0; pthread_create(&th, 0, setter, 0); a = spin_volatile(2000000000u); pthread_join(th, 0);
        g_flag_plain = 0; g_flag_vol = 0; pthread_create(&th, 0, setter, 0); b = spin_plain(2000000000u); pthread_join(th, 0);
        printf("4.5 wait for a flag set after 2 ms (-O2): volatile stops after %s passes; plain returns %u (%s)\n",
               a < 2000000000u ? "some" : "ALL", b, b == 2000000000u ? "it never saw the flag" : "it saw the flag");
    }
    return 0;
}
