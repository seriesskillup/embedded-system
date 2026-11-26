/* Chapter 2 project — the gateway's node bit sets (see nodes.h). */
#include "nodes.h"

static char *put_txt(char *p, const char *s) { while (*s) *p++ = *s++; return p; }
static char *put_u32(char *p, uint32_t v)
{
    char t[10]; int k = 0;
    do { t[k++] = (char)('0' + v % 10u); v /= 10u; } while (v);
    while (k) *p++ = t[--k];
    return p;
}
static void say(const nodes_t *g, char *l, char *end) { *end = '\0'; g->io->put_line(l); }

/* ---- the interrupt: one tick per millisecond; only it writes ticks ---- */
void nodes_tick_isr(nodes_t *g)
{
    g->ticks++;
    if (g->ticks % 500u == 0u) ev_post_isr(&g->events, 1u << EV_BEAT);
    if (g->ticks % (PERIOD_MIN * g->minute_ms) == 0u) ev_post_isr(&g->events, 1u << EV_PERIOD);
}

/* ---- the members of a set, as a line: lowest first (§2.2) ---- */
static char *put_members(char *p, set32 s)
{
    uint8_t m[32]; size_t n = set_to_list(s, m);
    if (n == 0u) return put_txt(p, " none");
    for (size_t i = 0; i < n; i++) { *p++ = ' '; p = put_u32(p, m[i]); }
    return p;
}

static void period_report(nodes_t *g)
{
    g->periods++;
    set32 missing = g->known & ~g->heard;                 /* known, but not heard this period */
    char l[160], *p = put_txt(l, "PERIOD "); p = put_u32(p, g->periods);
    p = put_txt(p, ": heard "); p = put_u32(p, (uint32_t)popcount_swar(g->heard));
    p = put_txt(p, " of "); p = put_u32(p, (uint32_t)popcount_swar(g->known)); p = put_txt(p, " known; missing:");
    p = put_members(p, missing);
    say(g, l, p);
    g->heard = 0u;                                        /* a new period */
}

/* ---- one whole packet ---- */
static void packet(nodes_t *g)
{
    uint32_t id = (uint32_t)g->pkt[1] | (uint32_t)g->pkt[2] << 8 | (uint32_t)g->pkt[3] << 16 | (uint32_t)g->pkt[4] << 24;
    uint32_t off = id - BATCH;
    if (off >= 16u * NODES || (off & 15u) != 0u) { g->n_unknown++; return; }
    unsigned k = off >> 4;                                /* the node's number, 0..15 */
    g->known = set_add(g->known, k);
    if (g->pkt[0] != 'D') return;                         /* a join: known, no sequence number to check */
    uint16_t seq = (uint16_t)(g->pkt[5] | g->pkt[6] << 8);
    bool resync;
    switch (seqwin_check(&g->win[k], seq, &g->n_lost, &resync)) {
    case SEQ_NEW:  g->n_new++; break;
    case SEQ_LATE: g->n_late++; break;
    case SEQ_DUP:  g->n_dup++; return;                    /* a repeat: not used, not "heard" again */
    case SEQ_OLD:  g->n_old++; return;
    }
    if (resync) {
        g->n_resync++;
        char l[40], *p = put_txt(l, "RESYNC node "); p = put_u32(p, k); say(g, l, p);
    }
    g->heard = set_add(g->heard, k);
}

static void feed(nodes_t *g, uint8_t b, uint32_t t)
{
    if (g->n > 0u && t - g->last_byte_ms > GAP_MS) { g->n_bad++; g->n = 0; }   /* a pause: start again */
    g->last_byte_ms = t;
    g->pkt[g->n++] = b;
    if (g->n == 8u && g->pkt[7] > 16u) { g->n_bad++; g->n = 0; return; }        /* a length that cannot be */
    if (g->n >= 8u && g->n == 8u + g->pkt[7] + 2u) { packet(g); g->n = 0; }    /* (Chapter 8 checks the CRC) */
}

static void stat(nodes_t *g)
{
    char l[200], *p = put_txt(l, "STAT new "); p = put_u32(p, g->n_new);
    p = put_txt(p, ", late "); p = put_u32(p, g->n_late); p = put_txt(p, ", dup "); p = put_u32(p, g->n_dup);
    p = put_txt(p, ", old "); p = put_u32(p, g->n_old); p = put_txt(p, ", lost "); p = put_u32(p, g->n_lost);
    unsigned holes = 0; for (unsigned k = 0; k < NODES; k++) holes += seqwin_holes(&g->win[k]);
    p = put_txt(p, ", holes "); p = put_u32(p, holes);
    p = put_txt(p, ", resync "); p = put_u32(p, g->n_resync); p = put_txt(p, ", bad "); p = put_u32(p, g->n_bad);
    p = put_txt(p, ", unknown "); p = put_u32(p, g->n_unknown);
    say(g, l, p);
}

static void console(nodes_t *g, char c)
{
    if (c != '\r' && c != '\n') { if (g->len < LINE_MAX - 1u) g->line[g->len++] = c; return; }
    g->line[g->len] = '\0';
    const char *s = g->line;
    if (s[0] == 's' && s[1] == 't' && s[2] == 'a' && s[3] == 't' && s[4] == '\0') stat(g);
    else if (s[0] == 'h' && s[1] == 'e' && s[2] == 'a' && s[3] == 'r' && s[4] == 'd' && s[5] == '\0') {
        char l[160], *p = put_txt(l, "HEARD"); p = put_members(p, g->heard);
        p = put_txt(p, "; missing:"); p = put_members(p, g->known & ~g->heard); say(g, l, p);
    }
    else if (g->len) { char l[40], *p = put_txt(l, "commands: heard, stat"); say(g, l, p); }
    g->len = 0;
}

void nodes_init(nodes_t *g, const io_t *io, uint32_t minute_ms)
{
    uint8_t *z = (uint8_t *)g;
    for (size_t i = 0; i < sizeof *g; i++) z[i] = 0u;
    g->io = io; g->minute_ms = minute_ms;
    for (unsigned k = 0; k < NODES; k++) seqwin_init(&g->win[k]);
    g->last_byte_ms = io->now_ms();
}

void nodes_poll(nodes_t *g)
{
    uint32_t t = g->io->now_ms();
    int b, c;
    for (int k = 0; k < 64 && (b = g->io->radio_byte()) >= 0; k++) feed(g, (uint8_t)b, t);
    uint32_t ev = ev_take_all(&g->events);                /* §2.4: copy and clear at once */
    int e;
    while ((e = ev_next(&ev)) >= 0) {                     /* the lowest event first */
        if (e == EV_BEAT) { g->led = !g->led; g->io->led(g->led); }
        else if (e == EV_PERIOD) period_report(g);
    }
    while ((c = g->io->console_char()) >= 0) console(g, (char)c);
}
