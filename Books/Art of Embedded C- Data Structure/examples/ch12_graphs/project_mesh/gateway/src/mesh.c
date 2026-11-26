/* Chapter 12 project — the gateway's mesh table (see mesh.h). */
#include <string.h>
#include "mesh.h"

static char *put_txt(char *p, const char *s) { while (*s) *p++ = *s++; return p; }
static char *put_u32(char *p, uint32_t v)
{
    char t[10]; int k = 0;
    do { t[k++] = (char)('0' + v % 10u); v /= 10u; } while (v);
    while (k) *p++ = t[--k];
    return p;
}
static char *put_v(char *p, uint8_t v) { return v == GW ? put_txt(p, "GW") : put_u32(p, v); }
static char *put_set(char *p, uint32_t s)
{
    if (s == 0u) return put_txt(p, " -");
    while (s != 0u) { uint8_t v = low_index(s); s &= s - 1u; *p++ = ' '; p = put_v(p, v); }
    return p;
}
static void say(const meshgw_t *g, char *l, char *end) { *end = '\0'; g->io->put_line(l); }

void mesh_gw_init(meshgw_t *g, const io_t *io, uint32_t period_ms)
{
    memset(g, 0, sizeof *g);
    g->io = io; g->period_ms = period_ms;
    g->next_ms = io->now_ms() + period_ms;
    mesh_init(&g->m);
    g->reached = BIT(GW);
    memset(g->hops, M_NONE, MESH_N); memset(g->via, M_NONE, MESH_N); memset(g->tree, M_NONE, MESH_N);
    g->hops[GW] = 0u;
    uf_init(&g->uf, MESH_N);
}

void mesh_gw_report(meshgw_t *g, uint8_t v, uint32_t heard, uint32_t fair, uint32_t poor)
{
    if (v >= MESH_N) return;
    mesh_report(&g->m, v, heard, fair, poor);
    g->at[v] = g->io->now_ms(); g->has |= BIT(v);
}

void mesh_gw_rebuild(meshgw_t *g)
{
    uint32_t now = g->io->now_ms(), max_age = MESH_AGE_PERIODS * g->period_ms;
    for (uint8_t v = 0; v < MESH_N; v++)                         /* drop the reports that are too old */
        if ((g->has & BIT(v)) && now - g->at[v] > max_age) { mesh_report(&g->m, v, 0u, 0u, 0u); g->has &= ~BIT(v); }
    g->oneway = mesh_links(&g->m);                               /* §12.2 */
    uint32_t before = g->reached;
    g->reached = mesh_bfs(&g->m, GW, g->hops, g->via);           /* §12.1.3 */
    (void)mesh_groups(&g->m, &g->uf);                            /* §12.3 */
    medge_t scratch[MESH_EMAX];                                  /* 408 bytes of stack, during the rebuild only */
    g->tree_cost = mesh_mst(&g->m, scratch, g->tree);            /* §12.4 */
    g->rebuilds++;
    char l[MESH_LINE_MAX + 64], *p;
    uint32_t lost = before & ~g->reached, back = g->reached & ~before;
    if (lost) { p = put_txt(l, "CUT"); p = put_set(p, lost); say(g, l, p); }
    if (back) { p = put_txt(l, "JOINED"); p = put_set(p, back); say(g, l, p); }
}

/* ---- the console ---- */
static const char *skip(const char *s) { while (*s == ' ') s++; return s; }
static const char *get_num(const char *s, uint32_t *v, uint32_t base, bool *ok)
{
    s = skip(s); uint32_t x = 0; int n = 0;
    for (;; s++, n++) {
        uint32_t d;
        if (*s >= '0' && *s <= '9') d = (uint32_t)(*s - '0');
        else if (base == 16u && *s >= 'a' && *s <= 'f') d = (uint32_t)(*s - 'a' + 10);
        else if (base == 16u && *s >= 'A' && *s <= 'F') d = (uint32_t)(*s - 'A' + 10);
        else break;
        if (d >= base || n >= 8) { *ok = false; return s; }
        x = x * base + d;
    }
    if (n == 0) *ok = false;
    *v = x;
    return s;
}

static void c_nbr(meshgw_t *g, const char *a)
{
    bool ok = true; uint32_t v, h, f = 0, p = 0;
    a = get_num(a, &v, 10u, &ok); a = get_num(a, &h, 16u, &ok);
    if (ok && *skip(a)) a = get_num(a, &f, 16u, &ok);
    if (ok && *skip(a)) a = get_num(a, &p, 16u, &ok);
    if (!ok || v >= MESH_N || *skip(a)) { g->io->put_line("ERR nbr <vertex 0-16> <heard hex> [fair hex] [poor hex]"); return; }
    mesh_gw_report(g, (uint8_t)v, h, f, p);
}

static void c_alarm(meshgw_t *g, const char *a)
{
    bool ok = true; uint32_t s;
    a = get_num(a, &s, 16u, &ok);
    if (!ok || *skip(a) || (s & ~(BIT(16) - 1u))) { g->io->put_line("ERR alarm <set of nodes, hex>"); return; }
    g->alarm = s;
}

static char *put_route(const meshgw_t *g, char *p, uint8_t v)
{
    if (g->hops[v] == M_NONE) return put_txt(p, " not reached");
    for (uint8_t x = v; ; x = g->via[x]) { *p++ = ' '; p = put_v(p, x); if (x == GW) break; }
    return p;
}

static void c_mesh(meshgw_t *g)
{
    char l[160], *p;
    for (uint8_t v = 0; v < MESH_N; v++) {
        if (!(g->has & BIT(v)) && g->m.link[v] == 0u) continue;
        p = put_txt(l, "NODE "); p = put_v(p, v);
        p = put_txt(p, " links "); p = put_u32(p, pop32(g->m.link[v]));
        p = put_txt(p, " hops ");
        if (g->hops[v] == M_NONE) p = put_txt(p, "-"); else p = put_u32(p, g->hops[v]);
        p = put_txt(p, " via "); p = (g->via[v] == M_NONE) ? put_txt(p, "-") : put_v(p, g->via[v]);
        p = put_txt(p, " tree "); p = (g->tree[v] == M_NONE) ? put_txt(p, "-") : put_v(p, g->tree[v]);
        p = put_txt(p, " group "); p = put_v(p, uf_find(&g->uf, v));
        say(g, l, p);
    }
    p = put_txt(l, "MESH one-way "); p = put_u32(p, g->oneway); p = put_txt(p, " rebuilds "); p = put_u32(p, g->rebuilds);
    say(g, l, p);
}

static void c_groups(meshgw_t *g)
{
    char l[160], *p;
    for (uint8_t r = 0; r < MESH_N; r++) {
        if (uf_find(&g->uf, r) != r) continue;                     /* one line per root */
        uint32_t s = 0;
        for (uint8_t v = 0; v < MESH_N; v++) if (uf_find(&g->uf, v) == r) s |= BIT(v);
        if (s == BIT(r) && r != GW && !(g->has & BIT(r))) continue;  /* a vertex that never reported */
        p = put_txt(l, (s & BIT(GW)) ? "GROUP (gateway):" : "GROUP (cut off):"); p = put_set(p, s);
        say(g, l, p);
    }
}

static void c_tree(meshgw_t *g)
{
    char l[160], *p;
    uint8_t s; uint16_t rx;
    uint32_t has_child = 0; uint8_t deep = 0;
    for (uint8_t v = 0; v < MESH_N; v++) {
        if (g->tree[v] != M_NONE) has_child |= BIT(g->tree[v]);
        uint8_t d = 0; for (uint8_t x = v; g->tree[x] != M_NONE; x = g->tree[x]) d++;
        if (d > deep) deep = d;
    }
    s = (uint8_t)pop32(g->reached);
    rx = 0; for (uint8_t v = 0; v < MESH_N; v++) if (g->reached & BIT(v)) rx = (uint16_t)(rx + pop32(g->m.link[v]));
    p = put_txt(l, "TREE senders"); p = put_set(p, has_child);
    p = put_txt(p, " ("); p = put_u32(p, pop32(has_child)); p = put_txt(p, ") cost "); p = put_u32(p, g->tree_cost);
    p = put_txt(p, " deepest "); p = put_u32(p, deep);
    p = put_txt(p, "; flooding sends "); p = put_u32(p, s); p = put_txt(p, " receptions "); p = put_u32(p, rx);
    say(g, l, p);
}

static void c_route(meshgw_t *g, const char *a)
{
    bool ok = true; uint32_t v;
    a = get_num(a, &v, 10u, &ok);
    if (!ok || v >= 16u || *skip(a)) { g->io->put_line("ERR route <node 0-15>"); return; }
    char l[160], *p = put_txt(l, "ROUTE"); p = put_route(g, p, (uint8_t)v);
    say(g, l, p);
}

static void c_why(meshgw_t *g)
{
    char l[160], *p = put_txt(l, "ALARM based on");
    p = put_set(p, g->alarm);
    uint32_t stale = g->alarm & ~g->reached;
    p = put_txt(p, "; cut off"); p = put_set(p, stale);
    say(g, l, p);
    for (uint32_t s = g->alarm & g->reached; s != 0u; s &= s - 1u) {
        uint8_t v = low_index(s);
        p = put_txt(l, "  node "); p = put_u32(p, v); p = put_txt(p, " hops "); p = put_u32(p, g->hops[v]);
        p = put_txt(p, ":"); p = put_route(g, p, v);
        say(g, l, p);
    }
    if (stale) g->io->put_line("WARNING the alarm uses data of nodes the gateway cannot reach now");
}

static void command(meshgw_t *g)
{
    g->line[g->len] = '\0';
    const char *s = skip(g->line), *a = s;
    while (*a && *a != ' ') a++;
    size_t n = (size_t)(a - s);
    if (n == 3 && strncmp(s, "nbr", 3) == 0) c_nbr(g, a);
    else if (n == 5 && strncmp(s, "alarm", 5) == 0) c_alarm(g, a);
    else if (n == 7 && strncmp(s, "rebuild", 7) == 0) mesh_gw_rebuild(g);
    else if (n == 4 && strncmp(s, "mesh", 4) == 0) c_mesh(g);
    else if (n == 6 && strncmp(s, "groups", 6) == 0) c_groups(g);
    else if (n == 4 && strncmp(s, "tree", 4) == 0) c_tree(g);
    else if (n == 5 && strncmp(s, "route", 5) == 0) c_route(g, a);
    else if (n == 3 && strncmp(s, "why", 3) == 0) c_why(g);
    else g->io->put_line("? nbr alarm rebuild mesh groups tree route why");
    g->len = 0;
}

void mesh_gw_poll(meshgw_t *g)
{
    uint32_t now = g->io->now_ms();
    if ((int32_t)(now - g->next_ms) >= 0) { mesh_gw_rebuild(g); g->next_ms += g->period_ms; }   /* wrap-safe */
    int c;
    while ((c = g->io->console_char()) >= 0) {
        if (c == '\n' || c == '\r') { if (g->len) command(g); }
        else if (g->len < MESH_LINE_MAX - 1u) g->line[g->len++] = (char)c;
    }
}
