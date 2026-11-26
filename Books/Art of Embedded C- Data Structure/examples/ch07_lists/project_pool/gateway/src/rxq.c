/* Chapter 7 project — the gateway's packet pool, its receive queue and its timers (see rxq.h). */
#include "rxq.h"

_Static_assert(sizeof(pkt_block_t) <= sizeof(pool_block_t), "a packet must fit in one block of the pool");

static char *put_txt(char *p, const char *s) { while (*s) *p++ = *s++; return p; }
static char *put_u32(char *p, uint32_t v)
{
    char t[10]; int k = 0;
    do { t[k++] = (char)('0' + v % 10u); v /= 10u; } while (v);
    while (k) *p++ = t[--k];
    return p;
}
static void say(const rxq_t *g, char *l, char *end) { *end = '\0'; g->io->put_line(l); }

static uint32_t now(const rxq_t *g) { return g->io->now_ms(); }

/* ---- the timers: one intrusive list sorted by deadline (§7.3) ---- */
static void start(rxq_t *g, uint8_t id, uint32_t deadline)
{
    (void)timer_cancel(&g->timers, &g->t[id]);     /* at most one entry per id: restart = cancel + insert */
    g->t[id].deadline = deadline;
    timer_insert(&g->timers, &g->t[id]);
}

void rxq_hold(rxq_t *g, uint32_t ms)
{
    if (ms == 0u) { (void)timer_cancel(&g->timers, &g->t[T_HOLD]); g->held = false; return; }   /* from the middle */
    g->held = true;
    start(g, T_HOLD, now(g) + ms);
}

static void report(rxq_t *g)
{
    char l[200], *p = put_txt(l, "REPORT packets ");
    p = put_u32(p, g->received); p = put_txt(p, ", forwarded "); p = put_u32(p, g->forwarded);
    p = put_txt(p, ", dropped (pool empty) "); p = put_u32(p, g->dropped_full);
    p = put_txt(p, ", bad length "); p = put_u32(p, g->dropped_len);
    p = put_txt(p, ", pool free "); p = put_u32(p, g->pool.free_now); p = put_txt(p, " of "); p = put_u32(p, POOL_BLOCKS);
    p = put_txt(p, ", low-water "); p = put_u32(p, g->pool.free_min);
    p = put_txt(p, ", queue max "); p = put_u32(p, g->rxq.max);
    p = put_txt(p, ", worst lateness "); p = put_u32(p, g->late_max); p = put_txt(p, " ms");
    say(g, l, p);
}

static void run_timers(rxq_t *g)
{
    soft_timer_t *t;
    while ((t = timer_pop_due(&g->timers, now(g))) != NULL) {      /* the head of the list, while it is due */
        uint32_t late = now(g) - t->deadline;
        if (late > g->late_max) g->late_max = late;
        switch (t->id) {                           /* periodic timers: deadline + period */
        case T_BEAT:   g->led_on = !g->led_on; if (g->io->led) g->io->led(g->led_on);
                       start(g, T_BEAT, t->deadline + BEAT_MS); break;
        case T_REPORT: report(g); start(g, T_REPORT, t->deadline + REPORT_MIN * g->minute_ms); break;
        case T_HOLD:   g->held = false; break;     /* one-shot: the consumer runs again */
        default: break;
        }
    }
}

/* ---- the producer: bytes -> one packet -> a pool block -> the tail of the queue ---- */
static void packet_done(rxq_t *g)
{
    g->received++;
    pkt_block_t *b = (pkt_block_t *)pool_alloc(&g->pool);   /* O(1); NULL when all blocks are in use */
    if (b == NULL) { g->dropped_full++; return; }           /* counted; the node sends it again later */
    b->len = g->n;
    for (uint8_t i = 0; i < g->n; i++) b->data[i] = g->buf[i];
    fifo_push(&g->rxq, &b->link);                           /* O(1) at the tail */
}

static void feed(rxq_t *g, uint8_t byte)
{
    uint32_t t = now(g);
    if (g->n > 0u && t - g->last_byte_ms > GAP_MS) { g->dropped_len++; g->n = 0; }   /* a pause: start again */
    g->last_byte_ms = t;
    g->buf[g->n++] = byte;
    if (g->n == 8u && g->buf[7] > 16u) { g->dropped_len++; g->n = 0; return; }       /* a length that cannot be */
    if (g->n >= 8u && g->n == 8u + g->buf[7] + 2u) { packet_done(g); g->n = 0; }
}

/* ---- the consumer: one packet per pass, oldest first ---- */
static void consume_one(rxq_t *g)
{
    if (g->held) return;
    link_t *l = fifo_pop(&g->rxq);
    if (l == NULL) return;
    pkt_block_t *b = CONTAINER_OF(l, pkt_block_t, link);     /* from the link back to its block (§7.3) */
    char line[16 + 3 * PKT_MAX], *p = put_txt(line, "PKT "); p = put_u32(p, b->len); *p++ = ' ';
    for (uint8_t i = 0; i < b->len; i++) { *p++ = "0123456789ABCDEF"[b->data[i] >> 4]; *p++ = "0123456789ABCDEF"[b->data[i] & 15u]; }
    say(g, line, p);
    g->forwarded++;
    (void)pool_free(&g->pool, b);                            /* the block goes back: the owner is the pool again */
}

/* ---- the console: `hold <ms>` and `stat` ---- */
static void console(rxq_t *g, char c)
{
    if (c != '\r' && c != '\n') { if (g->len < LINE_MAX - 1u) g->line[g->len++] = c; return; }
    g->line[g->len] = '\0';
    const char *s = g->line;
    if (s[0] == 'h' && s[1] == 'o' && s[2] == 'l' && s[3] == 'd' && s[4] == ' ') {
        uint32_t ms = 0; for (s += 5; *s >= '0' && *s <= '9'; s++) ms = ms * 10u + (uint32_t)(*s - '0');
        rxq_hold(g, ms);
        char l[40], *p = put_txt(l, ms ? "HOLD " : "HOLD cancelled"); if (ms) { p = put_u32(p, ms); p = put_txt(p, " ms"); }
        say(g, l, p);
    } else if (s[0] == 's' && s[1] == 't' && s[2] == 'a' && s[3] == 't' && s[4] == '\0') report(g);
    else if (g->len) { char l[40], *p = put_txt(l, "commands: hold <ms>, stat"); say(g, l, p); }
    g->len = 0;
}

void rxq_init(rxq_t *g, const io_t *io, uint32_t minute_ms)
{
    uint8_t *z = (uint8_t *)g;
    for (size_t i = 0; i < sizeof *g; i++) z[i] = 0u;
    g->io = io; g->minute_ms = minute_ms;
    pool_init(&g->pool);
    fifo_init(&g->rxq);
    g->timers.next = NULL;
    for (uint8_t i = 0; i < T_COUNT; i++) { g->t[i].id = i; g->t[i].link.next = NULL; }
    uint32_t t0 = now(g);
    start(g, T_BEAT, t0 + BEAT_MS);
    start(g, T_REPORT, t0 + REPORT_MIN * minute_ms);
}

void rxq_poll(rxq_t *g)
{
    int b, c;
    for (int k = 0; k < 64 && (b = g->io->radio_byte()) >= 0; k++) feed(g, (uint8_t)b);   /* at most 64 bytes */
    run_timers(g);
    consume_one(g);
    while ((c = g->io->console_char()) >= 0) console(g, (char)c);
}
