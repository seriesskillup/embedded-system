/* Chapter 13 — the field gateway, put together (see gw.h). Built on the gateway of Chapters 9 to 11; the parts of
 * Chapters 2 to 7 and 12 join it here. */
#include "gw.h"

static gw_t *the_gw;                               /* the front end's hooks have no context pointer: one gateway */

/* ---- text helpers: no printf ---- */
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
static char *put_2d(char *p, uint32_t v) { *p++ = (char)('0' + v / 10u % 10u); *p++ = (char)('0' + v % 10u); return p; }
static char *put_dC(char *p, int16_t t)            /* 0.1 degC -> "-12.3" */
{
    if (t < 0) { *p++ = '-'; t = (int16_t)-t; }
    p = put_u32(p, (uint32_t)t / 10u); *p++ = '.'; *p++ = (char)('0' + (uint32_t)t % 10u);
    return p;
}
static char *put_bin(char *p, uint8_t b)
{
    p = put_txt(p, "bin "); p = put_u32(p, b);
    p = put_txt(p, " (raw "); p = put_u32(p, (uint32_t)b << BIN_SHIFT); p = put_txt(p, "..");
    p = put_u32(p, ((uint32_t)b << BIN_SHIFT) + (1u << BIN_SHIFT) - 1u);
    return put_txt(p, ")");
}

/* ---- the output ring: say() queues one line; gw_poll() writes as much as USB takes ---- */
static uint16_t o_free(const gw_t *g) { return (uint16_t)(OBUF - 1u - ((g->o_head - g->o_tail) & (OBUF - 1u))); }

static void say(gw_t *g, const char *line, char *end)   /* the text line[0 .. end): a newline is added */
{
    size_t n = (size_t)(end - line);
    if (n + 2u > o_free(g)) { g->o_dropped++; return; }
    for (size_t i = 0; i < n; i++) { g->obuf[g->o_head] = line[i]; g->o_head = (uint16_t)((g->o_head + 1u) & (OBUF - 1u)); }
    g->obuf[g->o_head] = '\r'; g->o_head = (uint16_t)((g->o_head + 1u) & (OBUF - 1u));
    g->obuf[g->o_head] = '\n'; g->o_head = (uint16_t)((g->o_head + 1u) & (OBUF - 1u));
}
static void part_line(const char *s)               /* the settings and the mesh print through this: the console */
{
    const char *e = s; while (*e) e++;
    say(the_gw, s, (char *)e);
}

static uint32_t now_ms(const gw_t *g) { return g->io.now_ms(); }
static uint32_t silence_ms(const gw_t *g) { return (uint32_t)cfg_get(&g->cfg, S_TIMEOUT) * g->minute_ms; }   /* node.timeout */
static uint32_t report_ms(const gw_t *g) { return (uint32_t)cfg_get(&g->cfg, S_PERIOD) * g->minute_ms; }     /* report.period */
static uint8_t  dry_bin(const gw_t *g) { return (uint8_t)cfg_get(&g->cfg, S_LEVEL); }                         /* alarm.level */
static uint32_t hour(const gw_t *g) { return 60u * g->minute_ms; }
static uint8_t  nodes(const gw_t *g) { uint8_t n = 0; for (uint8_t k = 0; k < MAX_NODES; k++) n = (uint8_t)(n + g->fe.node[k].used); return n; }
static set32    used_set(const gw_t *g) { set32 s = 0; for (uint8_t k = 0; k < MAX_NODES; k++) if (g->fe.node[k].used) s = set_add(s, k); return s; }

uint64_t gw_uptime_ms(const gw_t *g) { return ms64_read(&g->uptime); }

/* ---- the field (Chapter 11), with the alarm's nodes for the mesh (Chapter 12) ---- */
static uint8_t to_bin(uint16_t mean) { uint16_t b = (uint16_t)(mean >> BIN_SHIFT); return (uint8_t)(b < BINS ? b : BINS - 1u); }

uint8_t gw_percentile_bin(const gw_t *g, uint32_t pct)
{
    uint32_t k = ((uint32_t)g->counted * pct + 99u) / 100u;
    return (uint8_t)fen_find(&g->field, k ? k : 1u);
}

static void alarm_check(gw_t *g)                   /* the alarm, and the nodes it is based on (for `mesh why`) */
{
    if (g->counted == 0u) { g->mesh.alarm = 0u; return; }
    uint8_t p10 = gw_percentile_bin(g, 10u);
    uint32_t s = 0;
    for (uint8_t k = 0; k < MAX_NODES; k++) if (g->bin[k] != 0xFFu && g->bin[k] <= p10) s = set_add(s, k);
    g->mesh.alarm = s;                             /* Chapter 12 shows the routes of these nodes */
    bool dry = p10 < dry_bin(g);
    if (dry != g->alarm) {
        char l[80], *p = put_txt(l, dry ? "ALARM the driest 10 % are below " : "ALARM over, the driest 10 % are at ");
        p = put_bin(p, dry ? dry_bin(g) : p10);
        say(g, l, p);
        g->alarm = dry;
    }
}

static void field_out(gw_t *g, uint8_t num)
{
    if (g->bin[num] == 0xFFu) return;
    fen_add(&g->field, g->bin[num], -1);
    g->bin[num] = 0xFFu; g->counted--;
}

static void field_set(gw_t *g, uint8_t num, uint16_t mean)
{
    field_out(g, num);
    g->bin[num] = to_bin(mean);
    fen_add(&g->field, g->bin[num], +1);
    g->counted++;
    alarm_check(g);
}

static void minute_end(gw_t *g)
{
    seg_set(&g->dry, g->dry_next, g->minute_low);
    g->dry_next = (uint8_t)((g->dry_next + 1u) % SEG_N);
    if (g->dry_minutes < SEG_N) g->dry_minutes++;
    g->minute_low = SEG_NONE;
}

uint16_t gw_driest_hour(const gw_t *g)
{
    uint16_t m = (uint16_t)(g->dry_minutes < HOUR_MIN ? g->dry_minutes : HOUR_MIN);
    if (m == 0u) return SEG_NONE;
    uint16_t next = g->dry_next, lo = (uint16_t)((next + SEG_N - m) % SEG_N);
    if (lo < next) return seg_min(&g->dry, lo, next);
    uint16_t a = seg_min(&g->dry, lo, SEG_N), b = next ? seg_min(&g->dry, 0, next) : SEG_NONE;
    return a < b ? a : b;
}

/* ---- the mesh (Chapter 12): reports from the front end, a rebuild per period, cut nodes out of the field ---- */
static void on_mesh(uint8_t v, uint32_t heard, uint32_t fair, uint32_t poor)
{
    gw_t *g = the_gw;
    if (v < MAX_NODES) g->mesh_known = set_add(g->mesh_known, v);
    mesh_gw_report(&g->mesh, v, heard, fair, poor);
}

static void mesh_rebuild(gw_t *g)
{
    mesh_gw_rebuild(&g->mesh);                     /* prints CUT and JOINED */
    set32 cut = g->mesh_known & ~g->mesh.reached & 0xFFFFu;
    uint8_t out = 0;
    for (uint8_t k = 0; k < MAX_NODES; k++)        /* a node cut off leaves the field: its value only gets older */
        if (set_has(cut, k) && g->bin[k] != 0xFFu) { field_out(g, k); out++; }
    if (out) {
        char l[48], *p = put_txt(l, "FIELD without "); p = put_u32(p, out); p = put_txt(p, " node(s) cut off");
        say(g, l, p);
        alarm_check(g);
    }
}

/* ---- the node list (Chapter 10) ---- */
static void tree_rebuild(gw_t *g)
{
    tkey_t k[TPOOL]; uint8_t num[TPOOL];
    size_t n = tree_inorder(&g->tree, k, TPOOL);
    for (size_t i = 0; i < n; i++) num[i] = g->tree.n[bst_index(&g->tree, k[i])].num;
    bst_build_balanced(&g->tree, k, (uint8_t)n);
    for (size_t i = 0; i < n; i++) g->tree.n[bst_index(&g->tree, k[i])].num = num[i];
}

static void do_save(gw_t *g) { (void)fe_cfg_save(&g->fe); tree_rebuild(g); g->dirty = false; }

static void forget(gw_t *g, uint8_t num, const char *why)
{
    uint32_t id = g->fe.node[num].id;
    fe_forget(&g->fe, num);
    (void)bst_delete(&g->tree, id);
    field_out(g, num);
    g->mesh_known = set_del(g->mesh_known, num);
    g->heard = set_del(g->heard, num);
    g->dirty = true;
    char l[32], *p = put_txt(l, why); p = put_hex32(p, id);
    say(g, l, p);
}

/* the front end calls this after a join and after every new data packet */
static void on_node(uint8_t num, uint32_t id, bool joined, uint16_t mean)
{
    gw_t *g = the_gw;
    g->heard = set_add(g->heard, num);             /* Chapter 2: heard this period */
    if (joined) {
        if (bst_insert(&g->tree, id)) g->tree.n[bst_index(&g->tree, id)].num = num;
        (void)iheap_start(&g->timers, num, now_ms(g) + silence_ms(g));
        g->dirty = true;
        return;
    }
    logrec_t *r = &g->log[g->log_head];
    *r = (logrec_t){ num, g->fe.node[num].win.head, mean };
    g->log_head = (uint8_t)((g->log_head + 1u) % LOG_LINES);
    if (g->log_n < LOG_LINES) g->log_n++;
    field_set(g, num, mean);
    if (mean < g->minute_low) g->minute_low = mean;
}

/* ---- the box temperature (Chapter 3): one NTC reading per minute ---- */
static void box_sample(gw_t *g)
{
    ntc_status st;
    int16_t t = ntc_to_dC(g->io.box_adc(), &st);
    g->box_ok = (st == NTC_OK);
    if (!g->box_ok) { g->box_out++; return; }      /* outside the table: counted, not stored */
    g->box_now = t;
    history_add(&g->box, t);
}

/* ---- the timers (Chapter 9) ---- */
static void report(gw_t *g)
{
    char l[128], *p = put_txt(l, "REPORT ");
    if (g->clock_min >= 0) {
        uint32_t m = ((uint32_t)g->clock_min + (now_ms(g) - g->clock_set_ms) / g->minute_ms) % 1440u;
        p = put_2d(p, m / 60u); *p++ = ':'; p = put_2d(p, m % 60u); *p++ = ' ';
    }
    p = put_txt(p, "nodes "); p = put_u32(p, nodes(g));
    p = put_txt(p, ", heard "); p = put_u32(p, (uint32_t)popcount_swar(g->heard & used_set(g)));
    if (g->counted) { p = put_txt(p, ", median "); p = put_bin(p, gw_percentile_bin(g, 50u)); }
    if (g->box_ok) { p = put_txt(p, ", box "); p = put_dC(p, g->box_now); p = put_txt(p, " C"); }
    p = put_txt(p, ", worst lateness "); p = put_u32(p, g->late_max); p = put_txt(p, " ms");
    say(g, l, p);
    g->heard = 0u;                                 /* a new period */
}

static void run_timer(gw_t *g, tmr_t t)
{
    uint32_t now = now_ms(g);
    if (t.id < MAX_NODES) {
        const node_rec_t *nd = &g->fe.node[t.id];
        if (!nd->used) return;
        if (now - nd->last_ms < silence_ms(g)) (void)iheap_start(&g->timers, t.id, nd->last_ms + silence_ms(g));
        else forget(g, t.id, "FORGET ");
        return;
    }
    switch (t.id) {                                /* periodic timers: deadline + period, never now + period */
    case T_SAVE:   if (g->dirty) do_save(g);
                   (void)iheap_start(&g->timers, T_SAVE, t.deadline + hour(g)); break;
    case T_REPORT: report(g); (void)iheap_start(&g->timers, T_REPORT, t.deadline + report_ms(g)); break;
    case T_BEAT:   g->led_on = !g->led_on; if (g->io.led) g->io.led(g->led_on);
                   (void)iheap_start(&g->timers, T_BEAT, t.deadline + BEAT_MS); break;
    case T_MINUTE: minute_end(g); cfg_reading(&g->cfg, g->io.moisture()); box_sample(g);
                   (void)iheap_start(&g->timers, T_MINUTE, t.deadline + g->minute_ms); break;
    case T_MESH:   mesh_rebuild(g); (void)iheap_start(&g->timers, T_MESH, t.deadline + g->minute_ms); break;
    default: break;
    }
}

static void run_timers(gw_t *g)
{
    const tmr_t *top;
    while ((top = iheap_peek(&g->timers)) != NULL && !tmr_before(now_ms(g), top->deadline)) {
        tmr_t t; (void)iheap_pop(&g->timers, &t);
        uint32_t late = now_ms(g) - t.deadline;
        if (late > g->late_max) g->late_max = late;
        run_timer(g, t);
    }
}

bool gw_remove(gw_t *g, uint32_t id)
{
    uint16_t num;
    if (!ht_find(&g->fe.ht, id, &num, NULL)) return false;
    (void)iheap_cancel(&g->timers, (uint8_t)num);
    forget(g, (uint8_t)num, "REMOVED ");
    return true;
}

/* ---- the console (Chapter 10): 17 words in one trie ---- */
static const char *const cmd_name[CMD_COUNT] = { "heard", "hold", "list", "log", "mesh", "node", "remove", "save", "set",
                                                 "show", "spell", "stat", "status", "temp", "time", "timers", "undo" };

static const char *skip_sp(const char *s) { while (*s == ' ') s++; return s; }
static const char *get_hex(const char *s, uint32_t *v, bool *ok)
{
    s = skip_sp(s); uint32_t x = 0; int n = 0;
    for (;; s++, n++) {
        char c = *s; uint32_t d;
        if (c >= '0' && c <= '9') d = (uint32_t)(c - '0');
        else if (c >= 'a' && c <= 'f') d = (uint32_t)(c - 'a' + 10);
        else if (c >= 'A' && c <= 'F') d = (uint32_t)(c - 'A' + 10);
        else break;
        x = (x << 4) | d;
    }
    *ok = n > 0 && n <= 8 && *skip_sp(s) == '\0'; *v = x;
    return s;
}

static void c_heard(gw_t *g, const char *a)        /* Chapter 2: the nodes heard this period, and those not */
{
    (void)a;
    uint8_t list[32]; set32 used = used_set(g);
    char l[128], *p = put_txt(l, "HEARD");
    size_t n = set_to_list(g->heard & used, list);
    for (size_t i = 0; i < n; i++) { *p++ = ' '; p = put_u32(p, list[i]); }
    p = put_txt(p, "; not yet");
    n = set_to_list(used & ~g->heard, list);
    if (n == 0) p = put_txt(p, " -");
    for (size_t i = 0; i < n; i++) { *p++ = ' '; p = put_u32(p, list[i]); }
    say(g, l, p);
}

static void c_hold(gw_t *g, const char *a)         /* Chapter 7: stop the consumer, so that the pool fills */
{
    a = skip_sp(a); uint32_t ms = 0; int n = 0;
    while (*a >= '0' && *a <= '9' && n < 7) { ms = ms * 10u + (uint32_t)(*a++ - '0'); n++; }
    char l[40], *p;
    if (n == 0 || *skip_sp(a)) { p = put_txt(l, "usage: hold <ms>"); say(g, l, p); return; }
    rx_hold(&g->rx, now_ms(g), ms);
    p = put_txt(l, "HOLD "); p = put_u32(p, ms); p = put_txt(p, " ms");
    say(g, l, p);
}

static void c_list(gw_t *g, const char *a)
{
    uint32_t lo = 0, hi = 0xFFFFFFFFu; bool ok = true;
    a = skip_sp(a);
    if (*a) {
        const char *b = a; while (*b && *b != ' ') b++;
        char first[12]; size_t n = (size_t)(b - a); if (n > 11u) n = 11u;
        for (size_t i = 0; i < n; i++) first[i] = a[i];
        first[n] = '\0';
        (void)get_hex(first, &lo, &ok); if (ok) (void)get_hex(b, &hi, &ok);
        if (!ok || lo > hi) { char l[40], *p = put_txt(l, "usage: list [first last], in hex"); say(g, l, p); return; }
    }
    g->gen = CMD_LIST; g->gen_key = lo; g->gen_hi = hi; g->gen_first = true; g->gen_count = 0;
}

static bool list_line(gw_t *g)
{
    tkey_t k; bool more;
    if (g->gen_first) more = (g->gen_key == 0u) ? bst_next(&g->tree, 0u, true, &k) : bst_next(&g->tree, g->gen_key - 1u, false, &k);
    else more = bst_next(&g->tree, g->gen_key, false, &k);
    g->gen_first = false;
    char l[64], *p = l;
    if (!more || k > g->gen_hi) { p = put_txt(p, "LIST end, "); p = put_u32(p, g->gen_count); p = put_txt(p, " nodes"); say(g, l, p); return false; }
    g->gen_key = k; g->gen_count++;
    uint8_t num = g->tree.n[bst_index(&g->tree, k)].num;
    p = put_txt(p, "  "); p = put_hex32(p, k); p = put_txt(p, "  node "); p = put_u32(p, num);
    p = put_txt(p, ", heard "); p = put_u32(p, (now_ms(g) - g->fe.node[num].last_ms) / 1000u); p = put_txt(p, " s ago");
    if (set_has(g->mesh_known & ~g->mesh.reached, num)) p = put_txt(p, ", CUT OFF");
    say(g, l, p);
    return true;
}

static void c_log(gw_t *g, const char *a)          /* the packet log (Chapter 10), or the receive path's events (Chapter 5) */
{
    a = skip_sp(a);
    if (a[0] == 'r' && a[1] == 'x' && a[2] == '\0') {
        static const char *const name[] = { "?", "boot", "ring full", "cut", "bad length", "pool full", "hold" };
        ev_t e[EV_N];
        size_t k = ev_newest(&g->rx.log, EV_N, e);  /* a copy; the interrupt may add one meanwhile (§5.3) */
        for (size_t i = 0; i < k; i++) {
            char l[48], *p = put_txt(l, "EV "); p = put_u32(p, e[i].t_ms); *p++ = ' ';
            p = put_txt(p, e[i].code <= RXE_HOLD ? name[e[i].code] : name[0]); *p++ = ' '; p = put_u32(p, e[i].arg);
            say(g, l, p);
        }
        char l[40], *p = put_txt(l, "EV lost "); p = put_u32(p, g->rx.log.lost); say(g, l, p);
        return;
    }
    if (*a) { char l[32], *p = put_txt(l, "usage: log [rx]"); say(g, l, p); return; }
    for (uint8_t i = 0; i < g->log_n; i++) {
        const logrec_t *r = &g->log[(g->log_head + LOG_LINES - g->log_n + i) % LOG_LINES];
        char l[48], *p = put_txt(l, "REC "); p = put_u32(p, r->num); *p++ = ' '; p = put_u32(p, r->seq); *p++ = ' '; p = put_u32(p, r->mean);
        say(g, l, p);
    }
    if (g->log_n == 0u) { char l[16], *p = put_txt(l, "LOG empty"); say(g, l, p); }
}

static void c_mesh(gw_t *g, const char *a)         /* Chapter 12: mesh, mesh groups, mesh tree, mesh route <n>, mesh why */
{
    a = skip_sp(a);
    mesh_gw_command(&g->mesh, *a ? a : "mesh");
}

static void c_node(gw_t *g, const char *a)
{
    uint32_t id; bool ok; uint16_t num;
    (void)get_hex(a, &id, &ok);
    char l[112], *p = put_txt(l, "NODE ");
    if (!ok) { p = put_txt(p, "usage: node <id in hex>"); say(g, l, p); return; }
    p = put_hex32(p, id);
    if (!ht_find(&g->fe.ht, id, &num, NULL)) { p = put_txt(p, " unknown"); say(g, l, p); return; }
    const node_rec_t *nd = &g->fe.node[num];
    p = put_txt(p, " number "); p = put_u32(p, num); p = put_txt(p, ", heard "); p = put_u32(p, (now_ms(g) - nd->last_ms) / 1000u);
    p = put_txt(p, " s ago, seq "); p = put_u32(p, nd->win.head);
    p = put_txt(p, ", missing in the window "); p = put_u32(p, seqwin_holes(&nd->win));
    if (num < MESH_N && g->mesh.hops[num] != M_NONE) { p = put_txt(p, ", hops "); p = put_u32(p, g->mesh.hops[num]); }
    say(g, l, p);
}

static void c_remove(gw_t *g, const char *a)
{
    uint32_t id; bool ok;
    (void)get_hex(a, &id, &ok);
    char l[48], *p = put_txt(l, "REMOVE ");
    if (!ok) { p = put_txt(p, "usage: remove <id in hex>"); say(g, l, p); return; }
    if (!gw_remove(g, id)) { p = put_hex32(p, id); p = put_txt(p, " unknown"); say(g, l, p); }
}

static void c_save(gw_t *g, const char *a)
{
    (void)a; do_save(g);
    char l[48], *p = put_txt(l, "SAVED, copy "); *p++ = g->fe.cfg_copy ? 'B' : 'A';
    p = put_txt(p, ", tree height "); p = put_u32(p, tree_height(&g->tree));
    say(g, l, p);
}

static void c_settings(gw_t *g, const char *a)     /* Chapter 6: set, show, spell, undo: the whole line goes to cfg */
{
    (void)a;
    cfg_command(&g->cfg, g->line);
}

static void c_stat(gw_t *g, const char *a) { (void)a; g->gen = CMD_STAT; g->gen_count = 0; }

static bool stat_line(gw_t *g)                     /* one part per line, one line per pass */
{
    char l[128], *p = l;
    switch (g->gen_count++) {
    case 0:
        p = put_txt(p, "STAT field: nodes "); p = put_u32(p, g->counted);
        if (g->counted) { p = put_txt(p, ", median "); p = put_bin(p, gw_percentile_bin(g, 50u));
                          p = put_txt(p, ", driest 10 % "); p = put_bin(p, gw_percentile_bin(g, 10u)); }
        p = put_txt(p, g->alarm ? ", ALARM" : ", no alarm");
        break;
    case 1: {
        uint16_t d = gw_driest_hour(g);
        p = put_txt(p, "     driest reading of the last hour: ");
        if (d == SEG_NONE) p = put_txt(p, "none yet"); else { p = put_txt(p, "raw "); p = put_u32(p, d); }
        break; }
    case 2:
        p = put_txt(p, "     packets ok "); p = put_u32(p, g->fe.st.ok);
        p = put_txt(p, ", bad CRC "); p = put_u32(p, g->fe.st.bad_crc);
        p = put_txt(p, ", repeats "); p = put_u32(p, g->fe.st.repeat);
        p = put_txt(p, ", late "); p = put_u32(p, g->fe.st.late);
        p = put_txt(p, ", lost "); p = put_u32(p, g->fe.st.lost);
        p = put_txt(p, ", mesh reports "); p = put_u32(p, g->fe.st.mesh);
        break;
    case 3: {
        uint32_t bytes_in = g->rx.bytes_in.n;      /* one aligned load: one writer (§4.2) */
        p = put_txt(p, "     receive: bytes "); p = put_u32(p, bytes_in);
        p = put_txt(p, ", dropped "); p = put_u32(p, g->rx.drops);
        p = put_txt(p, ", cut "); p = put_u32(p, g->rx.cut);
        p = put_txt(p, ", ring max "); p = put_u32(p, g->rx.fill_max); p = put_txt(p, " of "); p = put_u32(p, RX_N);
        p = put_txt(p, ", pool low "); p = put_u32(p, g->rx.pool.free_min); p = put_txt(p, ", pool full "); p = put_u32(p, g->rx.pool_full);
        break; }
    case 4:
        p = put_txt(p, "     mesh: rebuilds "); p = put_u32(p, g->mesh.rebuilds);
        p = put_txt(p, ", reached "); p = put_u32(p, (uint32_t)popcount_swar(g->mesh.reached & 0xFFFFu));
        p = put_txt(p, ", one-way "); p = put_u32(p, g->mesh.oneway);
        p = put_txt(p, "; settings: undo "); p = put_u32(p, undo_count(&g->cfg.undo));
        p = put_txt(p, ", spells "); p = put_u32(p, g->cfg.spells);
        break;
    default:
        p = put_txt(p, "     console: lines dropped "); p = put_u32(p, g->o_dropped);
        p = put_txt(p, ", timers "); p = put_u32(p, g->timers.h.n);
        p = put_txt(p, ", worst lateness "); p = put_u32(p, g->late_max); p = put_txt(p, " ms");
        say(g, l, p);
        return false;
    }
    say(g, l, p);
    return true;
}

static void c_status(gw_t *g, const char *a)
{
    (void)a;
    uint64_t up = gw_uptime_ms(g);                 /* Chapter 4: 64 bits, read hi, lo, hi */
    char l[128], *p = put_txt(l, "STATUS up "); p = put_u32(p, (uint32_t)(up / 1000u));
    p = put_txt(p, " s, nodes "); p = put_u32(p, nodes(g));
    p = put_txt(p, ", tree height "); p = put_u32(p, tree_height(&g->tree));
    p = put_txt(p, ", timers "); p = put_u32(p, g->timers.h.n);
    p = put_txt(p, ", waiting packets "); p = put_u32(p, rx_waiting(&g->rx));
    if (g->io.stack_used) { p = put_txt(p, ", stack used "); p = put_u32(p, g->io.stack_used()); p = put_txt(p, " B"); }
    say(g, l, p);
}

static void c_temp(gw_t *g, const char *a)         /* Chapter 3: the box temperature and its last hour */
{
    (void)a;
    char l[112], *p = put_txt(l, "TEMP ");
    uint32_t n = history_len(&g->box);
    if (n == 0u) { p = put_txt(p, "no reading yet"); }
    else {
        int16_t mn, mx; history_minmax(&g->box, n, &mn, &mx);
        int32_t sum = history_sum(&g->box, n);
        p = put_txt(p, "now "); p = put_dC(p, g->box_now);
        p = put_txt(p, " C, last "); p = put_u32(p, n); p = put_txt(p, " min: "); p = put_dC(p, mn);
        p = put_txt(p, " to "); p = put_dC(p, mx); p = put_txt(p, " C, mean "); p = put_dC(p, (int16_t)(sum / (int32_t)n));
    }
    p = put_txt(p, ", out of range "); p = put_u32(p, g->box_out);
    say(g, l, p);
}

static void c_time(gw_t *g, const char *a)
{
    a = skip_sp(a);
    uint32_t h = 0, m = 0; int nh = 0, nm = 0;
    while (*a >= '0' && *a <= '9' && nh < 2) { h = h * 10u + (uint32_t)(*a++ - '0'); nh++; }
    if (*a == ':') { a++; while (*a >= '0' && *a <= '9' && nm < 2) { m = m * 10u + (uint32_t)(*a++ - '0'); nm++; } }
    char l[32], *p = put_txt(l, "TIME ");
    if (nh == 0 || nm != 2 || h > 23u || m > 59u || *skip_sp(a)) { p = put_txt(p, "usage: time hh:mm"); say(g, l, p); return; }
    g->clock_min = (int32_t)(h * 60u + m); g->clock_set_ms = now_ms(g);
    p = put_2d(p, h); *p++ = ':'; p = put_2d(p, m);
    say(g, l, p);
}

static void c_timers(gw_t *g, const char *a) { (void)a; g->gen = CMD_TIMERS; g->gen_first = true; g->gen_base = now_ms(g); g->gen_count = 0; }

static bool timers_line(gw_t *g)
{
    const theap_t *h = &g->timers.h;
    int best = -1; uint32_t bo = 0;
    for (uint8_t i = 0; i < h->n; i++) {
        uint32_t off = h->a[i].deadline - g->gen_base; uint8_t id = h->a[i].id;
        bool after = g->gen_first || off > g->gen_off || (off == g->gen_off && id > g->gen_id);
        if (after && (best < 0 || off < bo || (off == bo && id < h->a[best].id))) { best = i; bo = off; }
    }
    char l[64], *p = l;
    if (best < 0 || g->gen_count >= h->n) {
        p = put_txt(p, "TIMERS end, "); p = put_u32(p, h->n); p = put_txt(p, " timers, worst lateness ");
        p = put_u32(p, g->late_max); p = put_txt(p, " ms"); say(g, l, p); return false;
    }
    g->gen_first = false; g->gen_off = bo; g->gen_id = h->a[best].id; g->gen_count++;
    p = put_txt(p, "  in "); p = put_u32(p, bo); p = put_txt(p, " ms  ");
    uint8_t id = g->gen_id;
    if (id < MAX_NODES) { p = put_txt(p, "silence check of node "); p = put_u32(p, id); }
    else p = put_txt(p, id == T_SAVE ? "save" : id == T_REPORT ? "report" : id == T_BEAT ? "heartbeat" :
                        id == T_MINUTE ? "minute: driest reading, reference sensor, box temperature" : "mesh rebuild");
    say(g, l, p);
    return true;
}

typedef struct { void (*run)(gw_t *g, const char *args); } cmd_t;
static const cmd_t cmds[CMD_COUNT] = {             /* one row per command; the trie gives the row number */
    [CMD_HEARD] = { c_heard }, [CMD_HOLD] = { c_hold }, [CMD_LIST] = { c_list }, [CMD_LOG] = { c_log },
    [CMD_MESH] = { c_mesh }, [CMD_NODE] = { c_node }, [CMD_REMOVE] = { c_remove }, [CMD_SAVE] = { c_save },
    [CMD_SET] = { c_settings }, [CMD_SHOW] = { c_settings }, [CMD_SPELL] = { c_settings }, [CMD_STAT] = { c_stat },
    [CMD_STATUS] = { c_status }, [CMD_TEMP] = { c_temp }, [CMD_TIME] = { c_time }, [CMD_TIMERS] = { c_timers },
    [CMD_UNDO] = { c_settings },
};

static void exec_line(gw_t *g)
{
    char word[16]; uint8_t n = 0, i = 0;
    while (i < g->len && g->line[i] == ' ') i++;
    while (i < g->len && g->line[i] != ' ' && n < sizeof word - 1u) word[n++] = g->line[i++];
    word[n] = '\0';
    g->line[g->len] = '\0';
    if (n == 0) return;
    uint8_t c = trie_lookup_nodes(cmd_trie, word, true, NULL);
    if (c < CMD_COUNT) {
        g->gen = GEN_NONE;
        if (cmds[c].run == c_settings) {           /* cfg reads the full word: give it the line with the word spelled out */
            char full[LINE_MAX + 8]; char *p = put_txt(full, cmd_name[c]); p = put_txt(p, g->line + i); *p = '\0';
            cfg_command(&g->cfg, full);
            for (uint8_t k = 0; k < MAX_NODES; k++)   /* node.timeout may have changed: move every silence check */
                if (g->fe.node[k].used) (void)iheap_start(&g->timers, k, g->fe.node[k].last_ms + silence_ms(g));
            return;
        }
        cmds[c].run(g, g->line + i);
        return;
    }
    char l[160], *p = put_txt(l, "unknown or ambiguous: "); p = put_txt(p, word);
    bool any = false;
    for (uint8_t k = 0; k < CMD_COUNT; k++) {
        const char *a = cmd_name[k], *b = word;
        while (*b && *a == *b) { a++; b++; }
        if (*b == '\0') { p = put_txt(p, any ? ", " : " ("); p = put_txt(p, cmd_name[k]); any = true; }
    }
    if (any) *p++ = ')';
    say(g, l, p);
}

void gw_console_char(gw_t *g, char c)
{
    if (c == '\r' || c == '\n') { exec_line(g); g->len = 0; return; }
    if (c == 0x08 || c == 0x7F) { if (g->len) g->len--; return; }
    if ((unsigned char)c < 0x20u) return;
    if (g->len < LINE_MAX - 1u) g->line[g->len++] = c;
}

/* ---- the interrupts ---- */
void gw_isr_tick(gw_t *g) { ms64_isr_tick(&g->uptime); }

void gw_isr_radio_byte(gw_t *g, uint8_t b)
{
    rx_isr_byte(&g->rx, b, g->io.now_ms());
    ev_post_isr(&g->events, EVF_RX);               /* the main loop knows there is work in the ring */
}

/* ---- the gateway ---- */
int gw_init(gw_t *g, const io_t *io, uint32_t minute_ms)
{
    uint8_t *b = (uint8_t *)g;
    for (size_t i = 0; i < sizeof *g; i++) b[i] = 0u;
    the_gw = g;
    g->io = *io; g->io.on_node = on_node; g->io.on_mesh = on_mesh;
    g->part_io = *io; g->part_io.put_line = part_line;
    g->minute_ms = minute_ms; g->gen = GEN_NONE; g->clock_min = -1;
    uint32_t now = now_ms(g);
    rx_init(&g->rx, now);
    cfg_init(&g->cfg, &g->part_io, minute_ms);
    mesh_gw_init(&g->mesh, &g->part_io, minute_ms);
    history_init(&g->box, 0u);
    iheap_init(&g->timers);
    tree_init(&g->tree);
    fen_init(&g->field);
    for (uint8_t k = 0; k < MAX_NODES; k++) g->bin[k] = 0xFFu;
    seg_init(&g->dry); g->minute_low = SEG_NONE;
    int copy = fe_init(&g->fe, &g->io);
    for (uint8_t k = 0; k < MAX_NODES; k++) {
        if (!g->fe.node[k].used) continue;
        g->fe.node[k].last_ms = now;
        if (bst_insert(&g->tree, g->fe.node[k].id)) g->tree.n[bst_index(&g->tree, g->fe.node[k].id)].num = k;
        (void)iheap_start(&g->timers, k, now + silence_ms(g));
    }
    tree_rebuild(g);
    (void)iheap_start(&g->timers, T_SAVE, now + hour(g));
    (void)iheap_start(&g->timers, T_REPORT, now + report_ms(g));
    (void)iheap_start(&g->timers, T_BEAT, now + BEAT_MS);
    (void)iheap_start(&g->timers, T_MINUTE, now + minute_ms);
    (void)iheap_start(&g->timers, T_MESH, now + minute_ms);
    return copy;
}

void gw_poll(gw_t *g)
{
    uint32_t now = now_ms(g);
    if (ev_take_all(&g->events) & EVF_RX) rx_poll(&g->rx, now);   /* 1. the bytes of the radio interrupt, if any came */
    uint8_t n = rx_take(&g->rx, now, g->pkt);                       /* 2. one packet per pass */
    if (n) fe_packet(&g->fe, g->pkt, n);
    run_timers(g);                                                  /* 3. what is due */
    if (g->gen != GEN_NONE && o_free(g) >= 160u) {                  /* 4. a long answer: one more line per pass */
        bool more = (g->gen == CMD_LIST) ? list_line(g) : (g->gen == CMD_STAT) ? stat_line(g) : timers_line(g);
        if (!more) g->gen = GEN_NONE;
    }
    size_t room = g->io.con_room();                                 /* 5. the console: what USB takes */
    while (room > 0u && g->o_tail != g->o_head) {
        size_t k = (g->o_head > g->o_tail) ? (size_t)(g->o_head - g->o_tail) : (size_t)(OBUF - g->o_tail);
        if (k > room) k = room;
        g->io.con_write(&g->obuf[g->o_tail], k);
        g->o_tail = (uint16_t)((g->o_tail + k) & (OBUF - 1u));
        room -= k;
    }
}

uint32_t gw_next_deadline(const gw_t *g) { const tmr_t *t = iheap_peek(&g->timers); return t ? t->deadline : now_ms(g) + 1000u; }
