/* Chapter 9 project — the gateway's timer service (see gw.h). */
#include "gw.h"

static gw_t *the_gw;                               /* the front end's hook has no context pointer: one gateway */

static char *put_txt(char *p, const char *s) { while (*s) *p++ = *s++; return p; }
static char *put_u32(char *p, uint32_t v)
{
    char t[10]; int k = 0;
    do { t[k++] = (char)('0' + v % 10u); v /= 10u; } while (v);
    while (k) *p++ = t[--k];
    return p;
}
static char *put_hex32(char *p, uint32_t v)
{
    for (int s = 28; s >= 0; s -= 4) *p++ = "0123456789ABCDEF"[(v >> s) & 0x0Fu];
    return p;
}
static void say(gw_t *g, char *line, char *end) { *end = '\0'; g->io.put_line(line); }

static uint32_t now_ms(const gw_t *g) { return g->io.now_ms(); }
static uint32_t hour(const gw_t *g) { return 60u * g->minute_ms; }
static uint8_t  nodes(const gw_t *g) { uint8_t n = 0; for (uint8_t k = 0; k < MAX_NODES; k++) n = (uint8_t)(n + g->fe.node[k].used); return n; }

static void forget(gw_t *g, uint8_t num, const char *why)   /* out of the node table; the list is saved later */
{
    uint32_t id = g->fe.node[num].id;
    fe_forget(&g->fe, num);
    g->dirty = true;
    char l[40], *p = put_txt(l, why); p = put_hex32(p, id);
    say(g, l, p);
}

/* the front end calls this after a join and after every new data packet */
static void on_node(uint8_t num, uint32_t id, bool joined, uint16_t mean)
{
    gw_t *g = the_gw;
    (void)id; (void)mean;
    if (joined) {                                  /* a new node: its silence check, one hour from now */
        (void)iheap_start(&g->timers, num, now_ms(g) + hour(g));
        g->dirty = true;
    }
    /* a data packet only writes last_ms in the node record (the front end does it): no heap work (§9.2) */
}

static void report(gw_t *g)
{
    char l[64], *p = put_txt(l, "REPORT nodes "); p = put_u32(p, nodes(g));
    p = put_txt(p, ", timers "); p = put_u32(p, g->timers.h.n);
    p = put_txt(p, ", worst lateness "); p = put_u32(p, g->late_max); p = put_txt(p, " ms");
    say(g, l, p);
}

static void run_timer(gw_t *g, tmr_t t)
{
    uint32_t now = now_ms(g);
    if (t.id < MAX_NODES) {                        /* the silence check of node t.id */
        const node_rec_t *nd = &g->fe.node[t.id];
        if (!nd->used) return;                     /* forgotten or removed in the meantime */
        if (now - nd->last_ms < hour(g)) (void)iheap_start(&g->timers, t.id, nd->last_ms + hour(g));   /* heard: again */
        else forget(g, t.id, "FORGET ");
        return;
    }
    switch (t.id) {                                /* periodic timers: deadline + period, never now + period */
    case T_SAVE:   if (g->dirty) { (void)fe_cfg_save(&g->fe); g->dirty = false; }
                   (void)iheap_start(&g->timers, T_SAVE, t.deadline + hour(g)); break;
    case T_REPORT: report(g); (void)iheap_start(&g->timers, T_REPORT, t.deadline + REPORT_MIN * g->minute_ms); break;
    case T_BEAT:   g->led_on = !g->led_on; if (g->led) g->led(g->led_on);
                   (void)iheap_start(&g->timers, T_BEAT, t.deadline + BEAT_MS); break;
    default: break;
    }
}

void gw_poll(gw_t *g)
{
    const tmr_t *top;
    while ((top = iheap_peek(&g->timers)) != NULL && !tmr_before(now_ms(g), top->deadline)) {   /* a[0] is due */
        tmr_t t; (void)iheap_pop(&g->timers, &t);
        uint32_t late = now_ms(g) - t.deadline;
        if (late > g->late_max) g->late_max = late;
        g->fired++;
        run_timer(g, t);
    }
}

bool gw_remove(gw_t *g, uint32_t id)
{
    uint16_t num;
    if (!ht_find(&g->fe.ht, id, &num, NULL)) return false;
    (void)iheap_cancel(&g->timers, (uint8_t)num);  /* O(log n) with the position table (§9.3) */
    forget(g, (uint8_t)num, "REMOVED ");
    return true;
}

int gw_init(gw_t *g, const io_t *radio_io, void (*led)(bool on), uint32_t minute_ms)
{
    the_gw = g;
    g->io = *radio_io; g->io.on_node = on_node;
    g->led = led; g->minute_ms = minute_ms;
    g->late_max = 0u; g->fired = 0u; g->led_on = false; g->dirty = false;
    iheap_init(&g->timers);
    int copy = fe_init(&g->fe, &g->io);
    uint32_t now = now_ms(g);
    for (uint8_t k = 0; k < MAX_NODES; k++)        /* the nodes of the saved list: one check each */
        if (g->fe.node[k].used) { g->fe.node[k].last_ms = now; (void)iheap_start(&g->timers, k, now + hour(g)); }
    (void)iheap_start(&g->timers, T_SAVE, now + hour(g));
    (void)iheap_start(&g->timers, T_REPORT, now + REPORT_MIN * minute_ms);
    (void)iheap_start(&g->timers, T_BEAT, now + BEAT_MS);
    return copy;
}

void gw_radio_byte(gw_t *g, uint8_t b) { fe_feed(&g->fe, b); }

uint32_t gw_next_deadline(const gw_t *g) { const tmr_t *t = iheap_peek(&g->timers); return t ? t->deadline : now_ms(g) + 1000u; }
