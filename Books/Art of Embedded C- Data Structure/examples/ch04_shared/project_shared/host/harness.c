/* Chapter 4 project — the host harness: one test per item of "What can go wrong" (§4.7).
 * cd examples/ch04_shared/project_shared/host
 * gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src -I. harness.c io_fake.c \
 *     irq_model.c ../gateway/src/shd.c ../gateway/src/shared.c -o h && ./h
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io_fake.h"

static int checks, fails;
static void check(int ok, const char *what) { checks++; if (!ok) { fails++; printf("FAIL: %s\n", what); } }

static shd_t g;
#define PERIOD 10000u

/* the sums of every REPORT line in fake_out; returns the number of lines; ok = 0 if one copy did not fit together */
static int reports(uint64_t *pk, uint64_t *by, uint64_t *crc, uint64_t *counted, uint64_t *lost, int *ok)
{
    int n = 0; *pk = *by = *crc = *counted = *lost = 0; *ok = 1;
    for (const char *p = strstr(fake_out, "REPORT"); p; p = strstr(p + 1, "REPORT")) {
        unsigned long a, b, c, d, e;
        const char *q = strstr(p, " pkts ");
        if (!q || sscanf(q, " pkts %lu bytes %lu crc %lu counted %lu mail-lost %lu", &a, &b, &c, &d, &e) != 5) { *ok = 0; break; }
        *pk += a; *by += b; *crc += c; *counted += d; *lost += e; n++;
        if (*pk < (1u << 16) && (*by != fake_len_sum[*pk] || *crc != fake_bad_sum[*pk])) *ok = 0;   /* a torn copy */
    }
    return n;
}
static int count(const char *what) { int n = 0; for (const char *p = strstr(fake_out, what); p; p = strstr(p + 1, what)) n++; return n; }
static int pkt_lines_whole(void)
{
    for (const char *p = strstr(fake_out, "PKT "); p; p = strstr(p + 1, "PKT ")) {
        unsigned n; char hex[80];
        if (sscanf(p, "PKT %u %79s", &n, hex) != 2 || strlen(hex) != 2u * n) return 0;
        unsigned b0, b; sscanf(hex, "%2x", &b0); if (b0 != n) return 0;
        sscanf(hex + 2, "%2x", &b);
        for (unsigned i = 1; i < n; i++) { unsigned x; sscanf(hex + 2 * i, "%2x", &x); if (x != b) return 0; }
    }
    return 1;
}
static void flush_report(void) { fake_type(""); fake_run(PERIOD); }   /* one more period: the last packets are reported */

int main(void)
{
    uint64_t pk, by, crc, cnt, lost; int ok;

    /* 1. a quiet minute: 16 nodes, one packet every 312 ms */
    shd_init(&g, &io_fake, PERIOD); fake_reset(&g, 312u);
    fake_run(60000u);
    int n = reports(&pk, &by, &crc, &cnt, &lost, &ok);
    check(n == 5 && ok, "a minute: a REPORT line every 10 s, each copy consistent");
    check(pk + 0u <= fake_sent && pk >= fake_sent - 32u && by == cnt, "a minute: the reports count the packets and bytes");
    check(count("PKT ") == (int)(fake_sent - fake_bad) && pkt_lines_whole(), "a minute: one whole PKT line per good packet");

    /* 2.-3. the interrupt at every k-th point inside the main loop: no count lost, every copy consistent */
    int all_ok = 1, none_lost = 1;
    for (uint32_t k = 1; k <= 7; k++) {
        shd_init(&g, &io_fake, PERIOD); fake_reset(&g, 3u);
        fake_run_preempt(40000u, k);
        fake_every_ms = 0; flush_report();
        reports(&pk, &by, &crc, &cnt, &lost, &ok);
        all_ok = all_ok && ok && pkt_lines_whole();
        none_lost = none_lost && pk == fake_sent && by == fake_sent_bytes && cnt == fake_sent_bytes && crc == fake_bad
                    && (uint64_t)count("PKT ") + lost == fake_sent - fake_bad;
        check(g_irq.primask == 0u && !g_irq.pending, "preempted: interrupts on and nothing pending after the main loop");
    }
    check(all_ok, "preempted at every point: every REPORT copy and every PKT line consistent");
    check(none_lost, "preempted at every point: no packet, byte or CRC error lost; PKT + mail-lost = good packets");

    /* 4.-5. the uptime across 2^32 ms (49.7 days), with the tick inside the reads */
    shd_init(&g, &io_fake, PERIOD); fake_reset(&g, 0u);
    g.time.lo = 0xFFFFF000u; g.time.hi = 0u;                       /* 4 096 ms before the wrap */
    uint64_t prev = 0; int mono = 1;
    for (int i = 0; i < 400; i++) {
        fake_out_clear(); fake_type("time"); fake_run_preempt(20u, 1u + (uint32_t)i % 3u);
        const char *p = strstr(fake_out, " = "); unsigned long long v = p ? strtoull(p + 3, 0, 10) : 0;
        if (i > 0 && (v < prev || v > prev + 1000u)) mono = 0;
        prev = v;
    }
    check(mono && prev > 0x100000000ull, "uptime: never torn, never backwards across 2^32 ms");
    fake_out_clear(); fake_type("time"); fake_run(1u);
    check(strstr(fake_out, "TIME up 49d 17:0") != NULL, "uptime: printed as 49 days 17 hours after the wrap");
    fake_out_clear(); fake_run(30000u);
    check(count("REPORT") == 3, "uptime: one REPORT per period across the wrap, no flood, no stall");

    /* 6. clear: by a baseline; the interrupt's counters keep running */
    shd_init(&g, &io_fake, PERIOD); fake_reset(&g, 100u);
    fake_run(5000u); fake_type("clear"); fake_run(1u); uint32_t at = fake_sent;
    fake_run(2000u); fake_out_clear(); fake_type("stat"); fake_run(1u);
    unsigned long s_pk = 0; const char *sp = strstr(fake_out, "pkts "); if (sp) sscanf(sp, "pkts %lu", &s_pk);
    check(s_pk == fake_sent - at && g.stat.packets == fake_sent, "clear: stat counts from the clear; the interrupt's totals stay");

    /* 7. the counters across 2^32 */
    shd_init(&g, &io_fake, PERIOD); fake_reset(&g, 50u);
    g.rx_bytes.n = g.bytes_last = 0xFFFFFF00u;
    g.stat.packets = g.stat.bytes = g.stat.crc_err = 0xFFFFFFF0u; g.at_report = g.at_clear = g.stat;
    fake_run(20000u); fake_every_ms = 0; flush_report();
    uint64_t sum_pk = 0, sum_by = 0, sum_cnt = 0;
    for (const char *p = strstr(fake_out, "REPORT"); p; p = strstr(p + 1, "REPORT")) {
        unsigned long a, b, c, d, e; const char *q = strstr(p, " pkts ");
        if (q && sscanf(q, " pkts %lu bytes %lu crc %lu counted %lu mail-lost %lu", &a, &b, &c, &d, &e) == 5) { sum_pk += a; sum_by += b; sum_cnt += d; }
    }
    check(sum_pk == fake_sent && sum_by == fake_sent_bytes && sum_cnt == fake_sent_bytes && g.stat.packets < 1000u, "counters across 2^32: the differences stay right");

    /* 8. the main loop away during a burst: the mailbox loses packets and counts them; the counters lose nothing */
    shd_init(&g, &io_fake, PERIOD); fake_reset(&g, 0u);
    fake_type("burst 200"); fake_run(1u);
    fake_type("busy 50"); fake_run(300u);
    fake_every_ms = 0; flush_report();
    reports(&pk, &by, &crc, &cnt, &lost, &ok);
    check(lost > 0u && (uint64_t)count("PKT ") + lost == fake_sent - fake_bad && pk == fake_sent && pkt_lines_whole(),
          "busy during a burst: lost packets are counted, PKT + lost = good packets, the counts are exact");
    fake_out_clear(); fake_type("crit"); fake_type("hello"); fake_run(1u);
    check(strstr(fake_out, "CRIT longest copy ") != NULL && strstr(fake_out, "? stat clear") != NULL, "console: crit, and help for an unknown word");

    printf("shared data harness: %d of %d checks passed\n", checks - fails, checks);
    printf("sizeof(shd_t) = %zu bytes: written by the interrupts %zu, by the main loop %zu\n", sizeof(shd_t),
           sizeof g.time + sizeof g.rx_bytes + sizeof g.stat + sizeof g.mail,
           sizeof(shd_t) - (sizeof g.time + sizeof g.rx_bytes + sizeof g.stat + sizeof g.mail));
    return fails != 0;
}
