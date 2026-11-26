/* Chapter 5 project — the gateway's receive path, first half (see rxp.h). */
#include "rxp.h"

static char *put_txt(char *p, const char *s) { while (*s) *p++ = *s++; return p; }
static char *put_u32(char *p, uint32_t v)
{
    char t[10]; int k = 0;
    do { t[k++] = (char)('0' + v % 10u); v /= 10u; } while (v);
    while (k) *p++ = t[--k];
    return p;
}
static void say(const rxp_t *g, char *l, char *end) { *end = '\0'; g->io->put_line(l); }
static void event(rxp_t *g, uint32_t t, uint8_t code, uint16_t arg) { ev_t e = { t, code, 0u, arg }; (void)ev_put(&g->log, &e); }

/* ---- the producer: the receive interrupt (§5.2) ---- */
void rxp_isr_byte(rxp_t *g, uint8_t b, uint32_t now_ms)
{
    uint16_t entry = b;
    if (now_ms - g->last_byte_ms > GAP_MS) entry |= RX_START;     /* the time is lost in the ring: mark it */
    if (g->hole) entry |= RX_HOLE;                                /* so is the drop */
    g->last_byte_ms = now_ms;
    uint32_t wr = g->rx.wr;
    if (wr - g->rx.rd == RX_N) {                                  /* full: drop, count, log once per burst */
        g->drops++; g->hole = true;
        if (!g->full_logged) { g->full_logged = true; event(g, now_ms, EV_RX_FULL, (uint16_t)g->drops); }
        return;
    }
    g->rx.buf[wr & (RX_N - 1u)] = entry;                          /* 1. the data */
    atomic_signal_fence(memory_order_release);
    g->rx.wr = wr + 1u;                                           /* 2. publish */
    g->hole = false;
}

static bool rx_get(rxp_t *g, uint16_t *e)
{
    uint32_t rd = g->rx.rd;
    if (g->rx.wr == rd) return false;
    atomic_signal_fence(memory_order_acquire);
    *e = g->rx.buf[rd & (RX_N - 1u)];
    atomic_signal_fence(memory_order_release);
    g->rx.rd = rd + 1u;
    return true;
}

/* ---- the consumer: packets from the bytes ---- */
static void emit(rxp_t *g)
{
    char line[16 + 2 * PKT_MAX], *p = put_txt(line, "PKT "); p = put_u32(p, g->n); *p++ = ' ';
    for (uint8_t i = 0; i < g->n; i++) { *p++ = "0123456789ABCDEF"[g->pkt[i] >> 4]; *p++ = "0123456789ABCDEF"[g->pkt[i] & 15u]; }
    say(g, line, p);
    g->packets++;
}

static void feed(rxp_t *g, uint16_t e, uint32_t t)
{
    g->bytes++;
    if ((e & (RX_START | RX_HOLE)) && g->n > 0u) { g->cut++; event(g, t, EV_CUT, g->n); g->n = 0; }   /* cut short */
    if (e & RX_HOLE) { g->skip = !(e & RX_START); if (g->skip) return; }   /* the middle of a packet: wait for a pause */
    else if (e & RX_START) g->skip = false;
    if (g->skip) return;
    g->pkt[g->n++] = (uint8_t)e;
    if (g->n == 8u && g->pkt[7] > 16u) { g->bad_len++; event(g, t, EV_BAD_LEN, g->pkt[7]); g->n = 0; return; }
    if (g->n >= 8u && g->n == 8u + g->pkt[7] + 2u) { emit(g); g->n = 0; }
}

static void report(rxp_t *g, const char *head)
{
    char l[160], *p = put_txt(l, head);
    p = put_txt(p, " bytes "); p = put_u32(p, g->bytes);
    p = put_txt(p, ", packets "); p = put_u32(p, g->packets);
    p = put_txt(p, ", dropped bytes "); p = put_u32(p, g->drops);
    p = put_txt(p, ", cut "); p = put_u32(p, g->cut);
    p = put_txt(p, ", bad length "); p = put_u32(p, g->bad_len);
    p = put_txt(p, ", ring max "); p = put_u32(p, g->fill_max); p = put_txt(p, " of "); p = put_u32(p, RX_N);
    p = put_txt(p, ", log lost "); p = put_u32(p, g->log.lost);
    say(g, l, p);
}

static void show_log(rxp_t *g)
{
    static const char *const name[] = { "?", "boot", "rx full", "rx ok", "cut", "bad length", "busy" };
    ev_t e[EV_N];
    size_t k = ev_newest(&g->log, EV_N, e);                       /* oldest first; nothing removed */
    for (size_t i = 0; i < k; i++) {
        char l[48], *p = put_txt(l, "LOG "); p = put_u32(p, e[i].t_ms); *p++ = ' ';
        p = put_txt(p, e[i].code <= EV_BUSY ? name[e[i].code] : name[0]); *p++ = ' '; p = put_u32(p, e[i].arg);
        say(g, l, p);
    }
}

static void console(rxp_t *g, char c)
{
    if (c != '\r' && c != '\n') { if (g->len < LINE_MAX - 1u) g->line[g->len++] = c; return; }
    g->line[g->len] = '\0';
    const char *s = g->line;
    if (s[0] == 'b' && s[1] == 'u' && s[2] == 's' && s[3] == 'y' && s[4] == ' ') {
        uint32_t ms = 0; for (s += 5; *s >= '0' && *s <= '9'; s++) ms = ms * 10u + (uint32_t)(*s - '0');
        event(g, g->io->now_ms(), EV_BUSY, (uint16_t)ms);
        g->io->busy_ms(ms);                                       /* the slow uplink: the ring must hold the bytes */
    } else if (s[0] == 'l' && s[1] == 'o' && s[2] == 'g' && s[3] == '\0') show_log(g);
    else if (s[0] == 's' && s[1] == 't' && s[2] == 'a' && s[3] == 't' && s[4] == '\0') report(g, "STAT");
    else if (g->len) { char l[40], *p = put_txt(l, "commands: busy <ms>, log, stat"); say(g, l, p); }
    g->len = 0;
}

void rxp_init(rxp_t *g, const io_t *io, uint32_t minute_ms)
{
    uint8_t *z = (uint8_t *)g;
    for (size_t i = 0; i < sizeof *g; i++) z[i] = 0u;
    g->io = io; g->minute_ms = minute_ms;
    ev_init(&g->log, EV_OVERWRITE);                               /* keep the newest events */
    uint32_t t = io->now_ms();
    g->last_byte_ms = t;
    g->beat_at = t + BEAT_MS; g->report_at = t + REPORT_MIN * minute_ms;
    event(g, t, EV_BOOT, 0u);
}

void rxp_poll(rxp_t *g)
{
    uint32_t t = g->io->now_ms(), fill = g->rx.wr - g->rx.rd;
    if (fill > g->fill_max) g->fill_max = fill;
    uint16_t e;
    for (int k = 0; k < 64 && rx_get(g, &e); k++) feed(g, e, t);  /* at most 64 bytes per pass */
    if (g->full_logged && g->rx.wr == g->rx.rd) {                  /* the burst is over: say so once */
        g->full_logged = false;                                    /* safe: the ring is empty, so the interrupt */
        event(g, t, EV_RX_OK, (uint16_t)g->drops);                 /* cannot find it full for 64 more bytes */
    }
    if (!time_before(t, g->beat_at)) { g->led = !g->led; g->io->led(g->led); g->beat_at += BEAT_MS; }      /* wrap-safe */
    if (!time_before(t, g->report_at)) { report(g, "REPORT"); g->report_at += REPORT_MIN * g->minute_ms; }
    int c;
    while ((c = g->io->console_char()) >= 0) console(g, (char)c);
}
