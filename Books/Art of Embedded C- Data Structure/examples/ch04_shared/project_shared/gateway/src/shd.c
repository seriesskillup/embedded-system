/* Chapter 4 project — the gateway's shared data (see shd.h). No RTOS, no malloc, no snprintf. */
#include <string.h>
#include "shd.h"

static char *put_txt(char *p, const char *s) { while (*s) *p++ = *s++; return p; }
static char *put_u64(char *p, uint64_t v)
{
    char t[20]; int n = 0;
    do { t[n++] = (char)('0' + (int)(v % 10u)); v /= 10u; } while (v != 0u);
    while (n > 0) *p++ = t[--n];
    return p;
}
static char *put_u32(char *p, uint32_t v) { return put_u64(p, v); }
static char *put_2(char *p, uint32_t v) { *p++ = (char)('0' + v / 10u); *p++ = (char)('0' + v % 10u); return p; }
static char *put_uptime(char *p, uint64_t ms)                     /* 49d 17:02:47.296 */
{
    uint64_t s = ms / 1000u;
    p = put_u64(p, s / 86400u); p = put_txt(p, "d ");
    p = put_2(p, (uint32_t)(s / 3600u % 24u)); *p++ = ':';
    p = put_2(p, (uint32_t)(s / 60u % 60u)); *p++ = ':';
    p = put_2(p, (uint32_t)(s % 60u)); *p++ = '.';
    uint32_t r = (uint32_t)(ms % 1000u);
    *p++ = (char)('0' + r / 100u); p = put_2(p, r % 100u);
    return p;
}
static void say(const shd_t *g, char *l, char *end) { *end = '\0'; g->io->put_line(l); }

uint64_t shd_now(const shd_t *g) { return ms64_read(&g->time); }

bool shd_in_burst(const shd_t *g)                                 /* interrupt context: the tick is its peer */
{
    uint32_t left = g->burst_until - g->time.lo;                   /* one load of each; a stale value is far away */
    return left != 0u && left <= SHD_BURST_MAX;
}

/* ---- the interrupts ---- */
void shd_tick_isr(shd_t *g) { ms64_isr_tick(&g->time); }

void shd_rx_isr(shd_t *g, const uint8_t *pkt, uint8_t n, bool crc_ok)
{
    cnt_isr_add(&g->rx_bytes, n);
    rxstat_isr_packet(&g->stat, n, crc_ok, g->time.lo);           /* one load: the low word of the uptime */
    if (crc_ok) (void)mail_isr_put(&g->mail, pkt, n);              /* full: counted in mail.lost */
}

/* ---- the main loop ---- */
static void copy_stat(shd_t *g, rxstat_t *out)                     /* measured: how long interrupts are off */
{
    uint32_t c0 = g->io->cycles();
    rxstat_copy(&g->stat, out);
    uint32_t c = g->io->cycles() - c0;
    if (c > g->crit_max) g->crit_max = c;
}

static char *put_delta(char *p, const char *name, const rxstat_t *now, const rxstat_t *base)
{
    p = put_txt(p, name);
    p = put_txt(p, " pkts "); p = put_u32(p, now->packets - base->packets);   /* differences: right across 2^32 */
    p = put_txt(p, " bytes "); p = put_u32(p, now->bytes - base->bytes);
    p = put_txt(p, " crc "); p = put_u32(p, now->crc_err - base->crc_err);
    return p;
}

static void report(shd_t *g, uint64_t now)
{
    rxstat_t s; char l[160], *p = put_txt(l, "REPORT up ");
    copy_stat(g, &s);
    uint32_t bytes = cnt_since(&g->rx_bytes, &g->bytes_last);
    p = put_uptime(p, now);
    p = put_delta(p, "", &s, &g->at_report);
    p = put_txt(p, " counted "); p = put_u32(p, bytes);
    uint32_t lost = g->mail.lost;                                  /* one 32-bit load */
    p = put_txt(p, " mail-lost "); p = put_u32(p, lost - g->mail_lost_seen);
    g->mail_lost_seen = lost;
    g->at_report = s;
    say(g, l, p);
}

static void command(shd_t *g)
{
    char l[160], *p = l;
    g->line[g->len] = '\0';
    uint64_t now = shd_now(g);
    if (strcmp(g->line, "stat") == 0) {
        rxstat_t s; copy_stat(g, &s);
        p = put_delta(p, "STAT since clear:", &s, &g->at_clear);
        p = put_txt(p, " last "); p = put_u32(p, (uint32_t)now - s.last_ms); p = put_txt(p, " ms ago");
    } else if (strcmp(g->line, "clear") == 0) {
        copy_stat(g, &g->at_clear);                                /* clear by a baseline: the interrupt's data stay */
        p = put_txt(p, "CLEAR");
    } else if (strcmp(g->line, "time") == 0) {
        p = put_txt(p, "TIME up "); p = put_uptime(p, now);
        p = put_txt(p, " = "); p = put_u64(p, now); p = put_txt(p, " ms");
    } else if (strcmp(g->line, "crit") == 0) {
        p = put_txt(p, "CRIT longest copy "); p = put_u32(p, g->crit_max); p = put_txt(p, " cycles");
    } else if (strncmp(g->line, "busy ", 5) == 0 || strncmp(g->line, "burst ", 6) == 0) {
        bool busy = g->line[2] == 's';
        uint32_t ms = 0; const char *q = g->line + (busy ? 5 : 6);
        while (*q >= '0' && *q <= '9' && ms < SHD_BURST_MAX / 10u) ms = ms * 10u + (uint32_t)(*q++ - '0');
        if (busy) { g->io->busy_ms(ms); p = put_txt(p, "BUSY "); }
        else { g->burst_until = (uint32_t)now + ms; p = put_txt(p, "BURST "); }   /* one 32-bit store */
        p = put_u32(p, ms); p = put_txt(p, " ms");
    } else {
        p = put_txt(p, "? stat clear time crit busy <ms> burst <ms>");
    }
    say(g, l, p);
    g->len = 0;
}

static void packet_line(shd_t *g)
{
    uint8_t pkt[MAIL_MAX];
    uint8_t n = mail_take(&g->mail, pkt);                          /* 0: no packet waiting */
    if (n == 0u) return;
    static const char hx[] = "0123456789abcdef";
    char l[16 + 2 * MAIL_MAX], *p = put_txt(l, "PKT "); p = put_u32(p, n); *p++ = ' ';
    for (uint8_t i = 0; i < n; i++) { *p++ = hx[pkt[i] >> 4]; *p++ = hx[pkt[i] & 15u]; }
    say(g, l, p);
}

void shd_init(shd_t *g, const io_t *io, uint32_t period_ms)
{
    memset(g, 0, sizeof *g);
    g->io = io;
    g->period_ms = period_ms;
}

void shd_poll(shd_t *g)
{
    packet_line(g);
    uint64_t now = shd_now(g);
    if (g->report_at == 0u) g->report_at = now + g->period_ms;     /* the first pass */
    if (now >= g->report_at) { report(g, now); g->report_at += g->period_ms; }
    int c;
    while ((c = g->io->console_char()) >= 0) {
        if (c == '\n' || c == '\r') { if (g->len) command(g); }
        else if (g->len < SHD_LINE_MAX - 1u) g->line[g->len++] = (char)c;
    }
}
