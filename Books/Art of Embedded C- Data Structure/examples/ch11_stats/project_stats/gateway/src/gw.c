/* Chapter 11 project — the gateway's field statistics and the irrigation alarm (see gw.h). */
#include "gw.h"

static gw_t *the_gw;                               /* the front end's hook has no context pointer: one gateway */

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
static char *put_bin(char *p, uint8_t b)          /* "bin 26 (raw 1664..1727)" */
{
    p = put_txt(p, "bin "); p = put_u32(p, b);
    p = put_txt(p, " (raw "); p = put_u32(p, (uint32_t)b << BIN_SHIFT); p = put_txt(p, "..");
    p = put_u32(p, ((uint32_t)b << BIN_SHIFT) + (1u << BIN_SHIFT) - 1u);
    return put_txt(p, ")");
}

/* ---- the output ring: say() queues one line; gw_poll() writes as much as USB takes ---- */
static uint8_t o_free(const gw_t *g) { return (uint8_t)(OBUF - 1u - (uint8_t)((g->o_head - g->o_tail) & (OBUF - 1u))); }

static void say(gw_t *g, const char *line, char *end)   /* the text line[0 .. end): a newline is added */
{
    size_t n = (size_t)(end - line);
    if (n + 2u > o_free(g)) { g->o_dropped++; return; }
    for (size_t i = 0; i < n; i++) { g->obuf[g->o_head] = line[i]; g->o_head = (uint8_t)((g->o_head + 1u) & (OBUF - 1u)); }
    g->obuf[g->o_head] = '\r'; g->o_head = (uint8_t)((g->o_head + 1u) & (OBUF - 1u));
    g->obuf[g->o_head] = '\n'; g->o_head = (uint8_t)((g->o_head + 1u) & (OBUF - 1u));
}

static uint32_t now_ms(const gw_t *g) { return g->io.now_ms(); }
static uint32_t hour(const gw_t *g) { return 60u * g->minute_ms; }
static uint8_t  nodes(const gw_t *g) { uint8_t n = 0; for (uint8_t k = 0; k < MAX_NODES; k++) n = (uint8_t)(n + g->fe.node[k].used); return n; }

/* ---- 3. the field: one count per soil node, in the bin of its latest value (§11.2) ---- */
static uint8_t to_bin(uint16_t mean) { uint16_t b = (uint16_t)(mean >> BIN_SHIFT); return (uint8_t)(b < BINS ? b : BINS - 1u); }

uint8_t gw_percentile_bin(const gw_t *g, uint32_t pct)      /* the bin where pct % of the counted nodes are reached */
{
    uint32_t k = ((uint32_t)g->counted * pct + 99u) / 100u;
    return (uint8_t)fen_find(&g->field, k ? k : 1u);
}

static void field_out(gw_t *g, uint8_t num)
{
    if (g->bin[num] == 0xFFu) return;
    fen_add(&g->field, g->bin[num], -1);           /* take the node out of its old bin */
    g->bin[num] = 0xFFu; g->counted--;
}

static void field_set(gw_t *g, uint8_t num, uint16_t mean)
{
    field_out(g, num);
    g->bin[num] = to_bin(mean);
    fen_add(&g->field, g->bin[num], +1);           /* ... and into the new one */
    g->counted++;
    bool dry = gw_percentile_bin(g, 10u) < DRY_BIN; /* the irrigation alarm, after every packet */
    if (dry != g->alarm) {
        char l[64], *p = put_txt(l, dry ? "ALARM the driest 10 % are below " : "ALARM over, the driest 10 % are at ");
        p = put_bin(p, dry ? (uint8_t)DRY_BIN : gw_percentile_bin(g, 10u));
        say(g, l, p);
        g->alarm = dry;
    }
}

/* ---- 4. the driest reading of the last hour: a segment tree of 64 minutes, used as a ring (§11.3) ---- */
static void minute_end(gw_t *g)                    /* the minute's lowest value becomes the newest leaf */
{
    seg_set(&g->dry, g->dry_next, g->minute_low);
    g->dry_next = (uint8_t)((g->dry_next + 1u) % SEG_N);
    if (g->dry_minutes < SEG_N) g->dry_minutes++;
    g->minute_low = SEG_NONE;
}

uint16_t gw_driest_hour(const gw_t *g)             /* the last 60 leaves: one range, or two when they wrap */
{
    uint16_t m = (uint16_t)(g->dry_minutes < HOUR_MIN ? g->dry_minutes : HOUR_MIN);
    if (m == 0u) return SEG_NONE;
    uint16_t next = g->dry_next, lo = (uint16_t)((next + SEG_N - m) % SEG_N);
    if (lo < next) return seg_min(&g->dry, lo, next);
    uint16_t a = seg_min(&g->dry, lo, SEG_N), b = next ? seg_min(&g->dry, 0, next) : SEG_NONE;
    return a < b ? a : b;
}

/* ---- 1. the node list in ID order: a search tree of 16 nodes (§10.2) ---- */
static void tree_rebuild(gw_t *g)                  /* balanced, from the in-order walk; the numbers come along */
{
    tkey_t k[TPOOL]; uint8_t num[TPOOL];
    size_t n = tree_inorder(&g->tree, k, TPOOL);
    for (size_t i = 0; i < n; i++) num[i] = g->tree.n[bst_index(&g->tree, k[i])].num;
    bst_build_balanced(&g->tree, k, (uint8_t)n);
    for (size_t i = 0; i < n; i++) g->tree.n[bst_index(&g->tree, k[i])].num = num[i];
}

static void do_save(gw_t *g)
{
    (void)fe_cfg_save(&g->fe);
    tree_rebuild(g);
    g->dirty = false;
}

static void forget(gw_t *g, uint8_t num, const char *why)   /* out of the node table, the tree and the field */
{
    uint32_t id = g->fe.node[num].id;
    fe_forget(&g->fe, num);
    (void)bst_delete(&g->tree, id);
    field_out(g, num);
    g->dirty = true;
    char l[32], *p = put_txt(l, why); p = put_hex32(p, id);
    say(g, l, p);
}

/* the front end calls this after a join and after every new data packet */
static void on_node(uint8_t num, uint32_t id, bool joined, uint16_t mean)
{
    gw_t *g = the_gw;
    if (joined) {                                  /* a new node: into the tree, and its silence check */
        if (bst_insert(&g->tree, id)) g->tree.n[bst_index(&g->tree, id)].num = num;
        (void)iheap_start(&g->timers, num, now_ms(g) + hour(g));
        g->dirty = true;                           /* the tree is rebuilt balanced at the next save */
        return;
    }
    logrec_t *r = &g->log[g->log_head];            /* a data packet: last_ms is written by the front end */
    *r = (logrec_t){ num, g->fe.node[num].last_seq, mean };
    g->log_head = (uint8_t)((g->log_head + 1u) % LOG_LINES);
    if (g->log_n < LOG_LINES) g->log_n++;
    field_set(g, num, mean);                       /* two fen_add and the alarm check (§11.2) */
    if (mean < g->minute_low) g->minute_low = mean;  /* the lowest value of this minute (§11.3) */
}

/* ---- the timers (Chapter 9) ---- */
static void report(gw_t *g)
{
    char l[96], *p = put_txt(l, "REPORT ");
    if (g->clock_min >= 0) {
        uint32_t m = ((uint32_t)g->clock_min + (now_ms(g) - g->clock_set_ms) / g->minute_ms) % 1440u;
        p = put_2d(p, m / 60u); *p++ = ':'; p = put_2d(p, m % 60u); *p++ = ' ';
    }
    p = put_txt(p, "nodes "); p = put_u32(p, nodes(g));
    if (g->counted) { p = put_txt(p, ", median "); p = put_bin(p, gw_percentile_bin(g, 50u)); }
    p = put_txt(p, ", worst lateness "); p = put_u32(p, g->late_max); p = put_txt(p, " ms");
    say(g, l, p);
}

static void run_timer(gw_t *g, tmr_t t)
{
    uint32_t now = now_ms(g);
    if (t.id < MAX_NODES) {                        /* the silence check of node t.id */
        const node_rec_t *nd = &g->fe.node[t.id];
        if (!nd->used) return;                     /* forgotten or removed in the meantime */
        if (now - nd->last_ms < hour(g)) (void)iheap_start(&g->timers, t.id, nd->last_ms + hour(g));
        else forget(g, t.id, "FORGET ");
        return;
    }
    switch (t.id) {                                /* periodic timers: deadline + period, never now + period */
    case T_SAVE:   if (g->dirty) do_save(g);
                   (void)iheap_start(&g->timers, T_SAVE, t.deadline + hour(g)); break;
    case T_REPORT: report(g); (void)iheap_start(&g->timers, T_REPORT, t.deadline + REPORT_MIN * g->minute_ms); break;
    case T_BEAT:   g->led_on = !g->led_on; if (g->con->led) g->con->led(g->led_on);
                   (void)iheap_start(&g->timers, T_BEAT, t.deadline + BEAT_MS); break;
    case T_MINUTE: minute_end(g); (void)iheap_start(&g->timers, T_MINUTE, t.deadline + g->minute_ms); break;
    default: break;
    }
}

static void run_timers(gw_t *g)
{
    const tmr_t *top;
    while ((top = iheap_peek(&g->timers)) != NULL && !tmr_before(now_ms(g), top->deadline)) {   /* a[0] is due */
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
    (void)iheap_cancel(&g->timers, (uint8_t)num);  /* O(log n) with the position table (Chapter 9) */
    forget(g, (uint8_t)num, "REMOVED ");
    return true;
}

/* ---- 2. the console: the commands (§10.4) ---- */
static const char *const cmd_name[CMD_COUNT] = { "list", "log", "node", "remove", "save", "stat", "status", "time", "timers" };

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
    *ok = n > 0 && n <= 8; *v = x;
    return s;
}

static void c_list(gw_t *g, const char *a)
{
    uint32_t lo = 0, hi = 0xFFFFFFFFu; bool ok;
    a = skip_sp(a);
    if (*a) { a = get_hex(a, &lo, &ok); if (ok) a = get_hex(a, &hi, &ok);
              if (!ok || lo > hi) { char l[40], *p = put_txt(l, "usage: list [first last], in hex"); say(g, l, p); return; } }
    g->gen = CMD_LIST; g->gen_key = lo; g->gen_hi = hi; g->gen_first = true; g->gen_count = 0;
}

static bool list_line(gw_t *g)                     /* one line of `list`; false when done */
{
    tkey_t k; bool more;
    if (g->gen_first) more = (g->gen_key == 0u) ? bst_next(&g->tree, 0u, true, &k) : bst_next(&g->tree, g->gen_key - 1u, false, &k);
    else more = bst_next(&g->tree, g->gen_key, false, &k);   /* the next larger ID: one path down, no stack */
    g->gen_first = false;
    char l[64], *p = l;
    if (!more || k > g->gen_hi) { p = put_txt(p, "LIST end, "); p = put_u32(p, g->gen_count); p = put_txt(p, " nodes"); say(g, l, p); return false; }
    g->gen_key = k; g->gen_count++;
    uint8_t num = g->tree.n[bst_index(&g->tree, k)].num;
    p = put_txt(p, "  "); p = put_hex32(p, k); p = put_txt(p, "  node "); p = put_u32(p, num);
    p = put_txt(p, ", heard "); p = put_u32(p, (now_ms(g) - g->fe.node[num].last_ms) / 1000u); p = put_txt(p, " s ago");
    say(g, l, p);
    return true;
}

static void c_log(gw_t *g, const char *a)
{
    (void)a;
    for (uint8_t i = 0; i < g->log_n; i++) {
        const logrec_t *r = &g->log[(g->log_head + LOG_LINES - g->log_n + i) % LOG_LINES];
        char l[48], *p = put_txt(l, "REC "); p = put_u32(p, r->num); *p++ = ' '; p = put_u32(p, r->seq); *p++ = ' '; p = put_u32(p, r->mean);
        say(g, l, p);
    }
    if (g->log_n == 0u) { char l[16], *p = put_txt(l, "LOG empty"); say(g, l, p); }
}

static void c_node(gw_t *g, const char *a)
{
    uint32_t id; bool ok; uint16_t num;
    (void)get_hex(a, &id, &ok);
    char l[96], *p = put_txt(l, "NODE ");
    if (!ok) { p = put_txt(p, "usage: node <id in hex>"); say(g, l, p); return; }
    p = put_hex32(p, id);
    if (!ht_find(&g->fe.ht, id, &num, NULL)) { p = put_txt(p, " unknown"); say(g, l, p); return; }   /* the hash table (Chapter 8) */
    const node_rec_t *nd = &g->fe.node[num];
    p = put_txt(p, " number "); p = put_u32(p, num); p = put_txt(p, ", heard "); p = put_u32(p, (now_ms(g) - nd->last_ms) / 1000u);
    p = put_txt(p, " s ago, seq "); p = put_u32(p, nd->last_seq);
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

static void c_stat(gw_t *g, const char *a)        /* four lines: one per pass of the main loop (stat_line) */
{
    (void)a;
    g->gen = CMD_STAT; g->gen_count = 0;
}

static bool stat_line(gw_t *g)                     /* the field statistics (§11.2, §11.3), then the packet counters */
{
    char l[96], *p = l;
    switch (g->gen_count++) {
    case 0:
        p = put_txt(p, "STAT nodes "); p = put_u32(p, g->counted);
        if (g->counted) { p = put_txt(p, ", median "); p = put_bin(p, gw_percentile_bin(g, 50u)); }
        break;
    case 1:
        if (g->counted == 0u) return stat_line(g);      /* no driest 10 % without nodes */
        p = put_txt(p, "     driest 10 % at "); p = put_bin(p, gw_percentile_bin(g, 10u)); p = put_txt(p, g->alarm ? ", ALARM" : ", no alarm");
        break;
    case 2: {
        uint16_t d = gw_driest_hour(g);
        p = put_txt(p, "     driest reading of the last hour: ");
        if (d == SEG_NONE) p = put_txt(p, "none yet"); else { p = put_txt(p, "raw "); p = put_u32(p, d); }
        break; }
    default:
        p = put_txt(p, "     packets ok "); p = put_u32(p, g->fe.st.ok);
        p = put_txt(p, ", bad CRC "); p = put_u32(p, g->fe.st.bad_crc);
        p = put_txt(p, ", repeats "); p = put_u32(p, g->fe.st.repeat);
        say(g, l, p);
        return false;
    }
    say(g, l, p);
    return true;
}

static void c_status(gw_t *g, const char *a)
{
    (void)a;
    char l[96], *p = put_txt(l, "STATUS up "); p = put_u32(p, (now_ms(g) - g->boot_ms) / 1000u);
    p = put_txt(p, " s, nodes "); p = put_u32(p, nodes(g));
    p = put_txt(p, ", tree height "); p = put_u32(p, tree_height(&g->tree));
    p = put_txt(p, ", timers "); p = put_u32(p, g->timers.h.n);
    p = put_txt(p, ", lines dropped "); p = put_u32(p, g->o_dropped);
    say(g, l, p);
}

static void c_time(gw_t *g, const char *a)
{
    a = skip_sp(a);
    uint32_t h = 0, m = 0; int nh = 0, nm = 0;
    while (*a >= '0' && *a <= '9' && nh < 2) { h = h * 10u + (uint32_t)(*a++ - '0'); nh++; }
    if (*a == ':') { a++; while (*a >= '0' && *a <= '9' && nm < 2) { m = m * 10u + (uint32_t)(*a++ - '0'); nm++; } }
    char l[32], *p = put_txt(l, "TIME ");
    if (nh == 0 || nm != 2 || h > 23u || m > 59u) { p = put_txt(p, "usage: time hh:mm"); say(g, l, p); return; }
    g->clock_min = (int32_t)(h * 60u + m); g->clock_set_ms = now_ms(g);
    p = put_2d(p, h); *p++ = ':'; p = put_2d(p, m);
    say(g, l, p);
}

static void c_timers(gw_t *g, const char *a)
{
    (void)a;
    g->gen = CMD_TIMERS; g->gen_first = true; g->gen_base = now_ms(g); g->gen_count = 0;
}

static bool timers_line(gw_t *g)                   /* one line of `timers`: the next entry in deadline order */
{
    const theap_t *h = &g->timers.h;
    int best = -1; uint32_t bo = 0;
    for (uint8_t i = 0; i < h->n; i++) {           /* a scan of at most 32 entries per line */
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
    else p = put_txt(p, id == T_SAVE ? "save" : id == T_REPORT ? "report" : id == T_BEAT ? "heartbeat" : "minute of the driest reading");
    say(g, l, p);
    return true;
}

typedef struct { void (*run)(gw_t *g, const char *args); } cmd_t;
static const cmd_t cmds[CMD_COUNT] = {             /* one row per command; the trie gives the row number */
    [CMD_LIST] = { c_list }, [CMD_LOG] = { c_log }, [CMD_NODE] = { c_node }, [CMD_REMOVE] = { c_remove },
    [CMD_SAVE] = { c_save }, [CMD_STAT] = { c_stat }, [CMD_STATUS] = { c_status }, [CMD_TIME] = { c_time },
    [CMD_TIMERS] = { c_timers },
};

static void exec_line(gw_t *g)
{
    char word[16]; uint8_t n = 0, i = 0;
    while (i < g->len && g->line[i] == ' ') i++;
    while (i < g->len && g->line[i] != ' ' && n < sizeof word - 1u) word[n++] = g->line[i++];
    word[n] = '\0';
    g->line[g->len] = '\0';
    if (n == 0) return;
    uint8_t c = trie_lookup_nodes(cmd_trie, word, true, NULL);   /* the word -> a command number (Listing 10.3) */
    if (c < CMD_COUNT) { g->gen = GEN_NONE; cmds[c].run(g, g->line + i); return; }   /* the number -> the work */
    char l[96], *p = put_txt(l, "unknown or ambiguous: "); p = put_txt(p, word);
    bool any = false;
    for (uint8_t k = 0; k < CMD_COUNT; k++) {      /* the commands that begin with it */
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

/* ---- the gateway ---- */
int gw_init(gw_t *g, const io_t *radio_io, const con_io_t *con, uint32_t minute_ms)
{
    uint8_t *b = (uint8_t *)g;
    for (size_t i = 0; i < sizeof *g; i++) b[i] = 0u;
    the_gw = g;
    g->io = *radio_io; g->io.on_node = on_node;
    g->con = con; g->minute_ms = minute_ms; g->gen = GEN_NONE; g->clock_min = -1;
    iheap_init(&g->timers);
    tree_init(&g->tree);
    fen_init(&g->field);
    for (uint8_t k = 0; k < MAX_NODES; k++) g->bin[k] = 0xFFu;
    seg_init(&g->dry); g->minute_low = SEG_NONE;
    int copy = fe_init(&g->fe, &g->io);
    uint32_t now = now_ms(g);
    g->boot_ms = now;
    for (uint8_t k = 0; k < MAX_NODES; k++) {      /* the nodes in flash: in the tree, with a silence check */
        if (!g->fe.node[k].used) continue;
        g->fe.node[k].last_ms = now;               /* they have an hour to speak after a restart */
        if (bst_insert(&g->tree, g->fe.node[k].id)) g->tree.n[bst_index(&g->tree, g->fe.node[k].id)].num = k;
        (void)iheap_start(&g->timers, k, now + hour(g));
    }
    tree_rebuild(g);
    (void)iheap_start(&g->timers, T_SAVE, now + hour(g));
    (void)iheap_start(&g->timers, T_REPORT, now + REPORT_MIN * minute_ms);
    (void)iheap_start(&g->timers, T_BEAT, now + BEAT_MS);
    (void)iheap_start(&g->timers, T_MINUTE, now + minute_ms);
    return copy;
}

void gw_radio_byte(gw_t *g, uint8_t b) { fe_feed(&g->fe, b); }

void gw_poll(gw_t *g)
{
    run_timers(g);
    if (g->gen != GEN_NONE && o_free(g) >= 80u) {  /* a long answer: one more line per pass */
        bool more = (g->gen == CMD_LIST) ? list_line(g) : (g->gen == CMD_STAT) ? stat_line(g) : timers_line(g);
        if (!more) g->gen = GEN_NONE;
    }
    size_t room = g->con->room();
    while (room > 0u && g->o_tail != g->o_head) {  /* write what fits; the rest waits for the next pass */
        size_t n = (g->o_head > g->o_tail) ? (size_t)(g->o_head - g->o_tail) : (size_t)(OBUF - g->o_tail);
        if (n > room) n = room;
        g->con->write(&g->obuf[g->o_tail], n);
        g->o_tail = (uint8_t)((g->o_tail + n) & (OBUF - 1u));
        room -= n;
    }
}

uint32_t gw_next_deadline(const gw_t *g) { const tmr_t *t = iheap_peek(&g->timers); return t ? t->deadline : now_ms(g) + 1000u; }
uint8_t  gw_height(const gw_t *g) { return tree_height(&g->tree); }
