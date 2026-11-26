/* Chapter 6 project, joined to the gateway in Chapter 13 — the gateway's settings console and its dry-spell watch (see cfg.h). */
#include "cfg.h"

/* ---- the settings tree, in flash (§6.4) ---- */
static const menu_t m_timeout = { "timeout", NULL, NULL, S_TIMEOUT };
static const menu_t m_spell   = { "spell",   NULL, NULL, S_SPELL };
static const menu_t m_level   = { "level",   NULL, &m_spell, S_LEVEL };
static const menu_t m_period  = { "period",  NULL, NULL, S_PERIOD };
static const menu_t m_power   = { "power",   NULL, NULL, S_POWER };
static const menu_t m_channel = { "channel", NULL, &m_power, S_CHANNEL };
static const menu_t g_node    = { "node",    &m_timeout, NULL, -1 };
static const menu_t g_alarm   = { "alarm",   &m_level, &g_node, -1 };
static const menu_t g_report  = { "report",  &m_period, &g_alarm, -1 };
static const menu_t g_radio   = { "radio",   &m_channel, &g_report, -1 };
const menu_t cfg_root         = { "",        &g_radio, NULL, -1 };

typedef struct { int16_t min, max, def; } limit_t;
static const limit_t lim[S_COUNT] = {
    [S_CHANNEL] = { 0, 15, 5 },  [S_POWER] = { 0, 20, 14 }, [S_PERIOD] = { 1, 60, 10 },
    [S_LEVEL]   = { 0, 63, 20 }, [S_SPELL] = { 1, 120, 10 }, [S_TIMEOUT] = { 5, 240, 60 },
};

/* ---- text ---- */
static char *put_txt(char *p, const char *s) { while (*s) *p++ = *s++; return p; }
static char *put_u32(char *p, uint32_t v)
{
    char t[10]; int k = 0;
    do { t[k++] = (char)('0' + v % 10u); v /= 10u; } while (v);
    while (k) *p++ = t[--k];
    return p;
}
static char *put_i32(char *p, int32_t v) { if (v < 0) { *p++ = '-'; return put_u32(p, (uint32_t)(-v)); } return put_u32(p, (uint32_t)v); }
static void say(const cfg_t *g, char *l, char *end) { *end = '\0'; g->io->put_line(l); }

/* ---- show: one line per setting, its path from the explicit stack (§6.4) ---- */
static void show_one(const menu_t *m, const menu_t *const *path, int depth, void *ctx)
{
    const cfg_t *g = (const cfg_t *)ctx;
    if (m->id < 0) return;                                /* a group: no line */
    char l[48], *p = l;
    for (int i = 1; i < depth; i++) { p = put_txt(p, path[i]->name); *p++ = '.'; }   /* path[0] is the root */
    p = put_txt(p, m->name); p = put_txt(p, " = "); p = put_i32(p, g->val[m->id]);
    say(g, l, p);
}

static const menu_t *const leaf[S_COUNT] = { &m_channel, &m_power, &m_period, &m_level, &m_spell, &m_timeout };

static void set_line(const cfg_t *g, const char *head, int id)
{
    static const char *const grp[S_COUNT] = { "radio.", "radio.", "report.", "alarm.", "alarm.", "node." };
    char l[48], *p = put_txt(l, head); p = put_txt(p, grp[id]); p = put_txt(p, leaf[id]->name);
    p = put_txt(p, " = "); p = put_i32(p, g->val[id]);
    say(g, l, p);
}

/* ---- the dry-spell watch: a monotonic stack of open readings (§6.3) ---- */
void cfg_reading(cfg_t *g, uint16_t value)
{
    uint32_t t = g->minute++;
    uint32_t longest = 0, from = 0, n_end = 0; uint16_t held = 0;
    while (g->top != g->bottom && value > g->open[(g->top - 1u) & (SPELL_N - 1u)].value) {   /* pop: answered */
        g->top--;
        open_t o = g->open[g->top & (SPELL_N - 1u)];
        uint32_t wait = t - o.minute;                     /* this reading is the first wetter one after o */
        n_end++;
        if (wait > longest) { longest = wait; from = o.minute; held = o.value; }
    }
    if (g->top - g->bottom == SPELL_N) { g->bottom++; g->forgotten++; }   /* full: forget the oldest open reading */
    g->open[g->top & (SPELL_N - 1u)] = (open_t){ t, value };
    g->top++;
    if (g->top - g->bottom > g->depth_max) g->depth_max = g->top - g->bottom;
    if (longest >= (uint32_t)g->val[S_SPELL]) {           /* one line per reading: the longest spell it ends */
        g->spells++;
        char l[96], *p = put_txt(l, "SPELL "); p = put_u32(p, held); p = put_txt(p, " or drier for ");
        p = put_u32(p, longest); p = put_txt(p, " min, from minute "); p = put_u32(p, from);
        p = put_txt(p, "; ended by "); p = put_u32(p, value);
        if (n_end > 1u) { p = put_txt(p, " ("); p = put_u32(p, n_end - 1u); p = put_txt(p, " shorter ended too)"); }
        say(g, l, p);
    }
}

static void show_open(cfg_t *g)
{
    char l[96], *p = put_txt(l, "OPEN "); p = put_u32(p, g->top - g->bottom); p = put_txt(p, " readings wait for a wetter one");
    if (g->top != g->bottom) {
        open_t o = g->open[g->bottom & (SPELL_N - 1u)];   /* the bottom: the oldest, and the wettest */
        p = put_txt(p, "; the oldest: "); p = put_u32(p, o.value); p = put_txt(p, " since minute "); p = put_u32(p, o.minute);
        p = put_txt(p, " ("); p = put_u32(p, g->minute - o.minute); p = put_txt(p, " min)");
    }
    say(g, l, p);
}

static void stat(cfg_t *g)
{
    char l[128], *p = put_txt(l, "STAT minute "); p = put_u32(p, g->minute);
    p = put_txt(p, ", undo "); p = put_u32(p, undo_count(&g->undo)); p = put_txt(p, " (forgotten "); p = put_u32(p, g->undo.forgotten);
    p = put_txt(p, "), spells "); p = put_u32(p, g->spells);
    p = put_txt(p, ", open max "); p = put_u32(p, g->depth_max); p = put_txt(p, " of "); p = put_u32(p, SPELL_N);
    p = put_txt(p, " (forgotten "); p = put_u32(p, g->forgotten);
    p = put_txt(p, "), stack used "); p = put_u32(p, g->io->stack_used()); p = put_txt(p, " B");
    say(g, l, p);
}

/* ---- the console ---- */
static bool word(const char *s, const char *w) { while (*w && *s == *w) { s++; w++; } return *w == '\0' && (*s == '\0' || *s == ' '); }

static void cmd_set(cfg_t *g, const char *s)
{
    char path[24]; size_t n = 0;
    while (*s == ' ') s++;
    while (*s && *s != ' ' && n < sizeof path - 1u) path[n++] = *s++;
    path[n] = '\0';
    while (*s == ' ') s++;
    int32_t v = 0; bool neg = (*s == '-'), digits = false; if (neg) s++;
    while (*s >= '0' && *s <= '9') { v = v * 10 + (*s++ - '0'); digits = true; if (v > 100000) break; }
    if (neg) v = -v;
    const menu_t *m = menu_find(&cfg_root, path);
    char l[48], *p;
    if (m == NULL || m->id < 0) { p = put_txt(l, "ERR no setting "); p = put_txt(p, path); say(g, l, p); return; }
    if (!digits || *s != '\0' || v < lim[m->id].min || v > lim[m->id].max) {
        p = put_txt(l, "ERR "); p = put_txt(p, m->name); p = put_txt(p, ": "); p = put_i32(p, lim[m->id].min);
        p = put_txt(p, " to "); p = put_i32(p, lim[m->id].max); say(g, l, p); return;
    }
    undo_push(&g->undo, (undo_t){ (uint8_t)m->id, g->val[m->id] });   /* never fails: forgets the oldest */
    g->val[m->id] = (int16_t)v;
    set_line(g, "SET ", m->id);
}

static void cmd_undo(cfg_t *g)
{
    undo_t e;
    if (!undo_pop(&g->undo, &e)) { char l[24], *p = put_txt(l, "nothing to undo"); say(g, l, p); return; }
    g->val[e.id] = e.old;
    set_line(g, "UNDO ", e.id);
}

static void console(cfg_t *g, char c)
{
    if (c != '\r' && c != '\n') { if (g->len < CFG_LINE_MAX - 1u) g->line[g->len++] = c; return; }
    g->line[g->len] = '\0';
    const char *s = g->line;
    if (word(s, "show")) {
        if (!menu_walk(&cfg_root, show_one, g)) { char l[24], *p = put_txt(l, "ERR tree too deep"); say(g, l, p); }
    }
    else if (word(s, "set")) cmd_set(g, s + 3);
    else if (word(s, "undo")) cmd_undo(g);
    else if (word(s, "spell")) show_open(g);
    else if (word(s, "stat")) stat(g);
    else if (g->len) { char l[48], *p = put_txt(l, "commands: show, set <path> <value>, undo, spell, stat"); say(g, l, p); }
    g->len = 0;
}

void cfg_init(cfg_t *g, const io_t *io, uint32_t minute_ms)
{
    uint8_t *z = (uint8_t *)g;
    for (size_t i = 0; i < sizeof *g; i++) z[i] = 0u;
    g->io = io; g->minute_ms = minute_ms;
    for (int i = 0; i < S_COUNT; i++) g->val[i] = lim[i].def;
    undo_init(&g->undo);
    uint32_t t = io->now_ms();
    g->next_read_at = t + minute_ms; g->beat_at = t + CFG_BEAT_MS;
}

/* Chapter 13: the gateway's console passes a whole line here (show, set, undo, spell); the minute timer calls
 * cfg_reading, and the gateway reads the settings in val[] */
void cfg_command(cfg_t *g, const char *line)
{
    g->len = 0;
    for (const char *s = line; *s; s++) console(g, *s);
    console(g, '\r');
}

int16_t cfg_get(const cfg_t *g, int id) { return g->val[id]; }
