/* Chapter 4 — host-test of the shared data, with the interrupt fired at every PREEMPT() point (irq_model.c).
 * gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_shared.c shared.c irq_model.c -o t && ./t
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "shared.h"

/* ---- §4.2 a counter with one writer ---- */
static cnt_t g_cnt;
static void isr_cnt(void) { cnt_isr_add(&g_cnt, 1u); }

/* ---- §4.3 the 64-bit time ---- */
static ms64_t g_t;
static void isr_tick(void) { ms64_isr_tick(&g_t); }

/* ---- §4.4 the record: packet k has 20 bytes, a CRC error when k % 3 == 0, and arrives at 10 k ms ---- */
static rxstat_t g_s;
static void isr_packet(void) { uint32_t k = g_s.packets + 1u; rxstat_isr_packet(&g_s, 20u, k % 3u != 0u, 10u * k); }
static bool consistent(const rxstat_t *c)
{
    return c->bytes == 20u * c->packets && c->crc_err == c->packets / 3u && c->last_ms == 10u * c->packets;
}

/* ---- §4.5 the mailbox: packet k is k % 31 + 1 bytes, each byte k ---- */
static mail_t g_m; static uint32_t g_sent;
static void isr_mail(void) { uint8_t p[MAIL_MAX]; uint8_t n = (uint8_t)(g_sent % 31u + 1u); memset(p, (int)(g_sent & 0xFFu), n); (void)mail_isr_put(&g_m, p, n); g_sent++; }

static void nested(void) { CRIT_ENTER(); PREEMPT(); CRIT_EXIT(); }   /* a function that has its own critical section */

int main(void)
{
    /* §4.2: 1000 periods, the interrupt every k points; the reports add up to every count, across the 2^32 wrap */
    for (uint32_t every = 1; every <= 9; every++) {
        g_cnt.n = 0xFFFFFF00u; uint32_t last = g_cnt.n, sum = 0;
        irq_model_reset(isr_cnt, 1u, every);
        for (int p = 0; p < 1000; p++) { for (int w = 0; w < 5; w++) PREEMPT(); sum += cnt_since(&g_cnt, &last); }
        g_irq.first = 0; sum += cnt_since(&g_cnt, &last);
        assert(sum == g_irq.fired);
    }

    /* §4.3: the tick at every point of the read, near the wrap of lo; the value is never torn */
    for (uint32_t first = 1; first <= 6; first++)
        for (uint32_t every = 0; every <= 3; every++) {
            g_t.lo = 0xFFFFFFF0u; g_t.hi = 7u;
            uint64_t prev = ((uint64_t)7u << 32) | 0xFFFFFFF0u;
            irq_model_reset(isr_tick, first, every);
            for (int i = 0; i < 64; i++) {
                uint64_t before = ((uint64_t)g_t.hi << 32) | g_t.lo;
                uint64_t v = ms64_read(&g_t);
                uint64_t after = ((uint64_t)g_t.hi << 32) | g_t.lo;
                assert(v >= before && v <= after && v >= prev);
                prev = v;
            }
        }

    /* §4.4: the interrupt at every point of the copy: it waits for the end of the critical section */
    for (uint32_t first = 1; first <= 4; first++)
        for (uint32_t every = 0; every <= 3; every++) {
            memset(&g_s, 0, sizeof g_s);
            irq_model_reset(isr_packet, first, every);
            for (int i = 0; i < 200; i++) { rxstat_t c; PREEMPT(); rxstat_copy(&g_s, &c); assert(consistent(&c)); }
            assert(g_irq.primask == 0u && !g_irq.pending);
        }
    /* a nested critical section: the interrupt stays off until the outer one ends */
    irq_model_reset(isr_cnt, 1u, 0u); g_cnt.n = 0;
    { CRIT_ENTER(); nested(); assert(g_cnt.n == 0u && g_irq.pending); CRIT_EXIT(); }
    assert(g_cnt.n == 1u && !g_irq.pending);

    /* §4.5: every packet taken is whole; taken + lost = sent */
    for (uint32_t every = 1; every <= 5; every++) {
        memset(&g_m, 0, sizeof g_m); g_sent = 0;
        irq_model_reset(isr_mail, 1u, every);
        uint32_t taken = 0; uint8_t out[MAIL_MAX];
        for (int i = 0; i < 5000; i++) {
            uint8_t n = mail_take(&g_m, out);
            if (n) { taken++; for (uint8_t j = 1; j < n; j++) assert(out[j] == out[0]); assert(n == (uint8_t)(out[0] % 31u + 1u) || g_sent > 256u); }
            PREEMPT();
        }
        g_irq.first = 0;
        if (mail_take(&g_m, out)) taken++;
        assert(taken + g_m.lost == g_sent);
    }
    uint8_t z[1];
    memset(&g_m, 0, sizeof g_m); assert(!mail_isr_put(&g_m, z, 0u) && mail_take(&g_m, z) == 0u);

    printf("ch04 tests: all passed\n");
    return 0;
}
