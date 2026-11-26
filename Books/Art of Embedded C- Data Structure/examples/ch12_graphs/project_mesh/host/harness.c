/* Chapter 12 project — the host harness: one test per item of "What can go wrong" (§12.6).
 * cd examples/ch12_graphs/project_mesh/host
 * gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src -I../.. harness.c io_fake.c \
 *     ../gateway/src/mesh.c ../gateway/src/graphs.c ../../contrast.c ../../hashcrc.c ../../crc16_table.c -o h && ./h
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io_fake.h"
#include "contrast.h"

static int checks, fails;
static void check(int ok, const char *what) { checks++; if (!ok) { fails++; printf("FAIL: %s\n", what); } }
static int has(const char *s) { return strstr(fake_out, s) != NULL; }
static int count(const char *s) { int n = 0; for (const char *p = strstr(fake_out, s); p; p = strstr(p + 1, s)) n++; return n; }

static meshgw_t g;
#define PERIOD 10000u

static void send_reports(const mesh_t *src, uint32_t silent)    /* every vertex reports, as 'N' packets would */
{
    char l[80];
    for (uint8_t v = 0; v < MESH_N; v++) {
        if (silent & BIT(v)) continue;
        snprintf(l, sizeof l, "nbr %u %X %X %X", v, (unsigned)src->heard[v], (unsigned)src->fair[v], (unsigned)src->poor[v]);
        fake_type(l);
    }
}

static uint32_t rs = 77u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    mesh_t field; field_mesh(&field);

    /* 1. the field: links both ways only, hops and routes */
    fake_reset(0u); mesh_gw_init(&g, &io_fake, PERIOD);
    send_reports(&field, 0u); fake_type("rebuild"); fake_type("mesh"); fake_type("route 15"); fake_type("tree");
    fake_run(&g, 0u);
    check(has("NODE 15 links 4 hops 4 via 7") && has("NODE 10 links 9 hops 3") && has("MESH one-way 1"),
          "the field: node 15 has 4 links (the one-way report from 10 is not one), 4 hops via 7");
    check(has("ROUTE 15 7 2 0 GW"), "route 15: 15 7 2 0 GW");
    check(has("TREE senders") && has("(13) cost 16 deepest 7; flooding sends 17 receptions 120"),
          "tree: the least-cost tree has 13 senders and cost 16; flooding 17 sends, 120 receptions");
    check(!has("CUT") && has("JOINED 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15"), "the first rebuild: every node joins, none is cut");

    /* 2. a barrier between columns 1 and 2: the right half is cut off, and the alarm warns */
    mesh_t cut = field; field_cut(&cut);
    fake_out_clear(); send_reports(&cut, 0u); fake_type("alarm 0C01"); fake_run(&g, PERIOD);
    fake_type("groups"); fake_type("why"); fake_type("route 11"); fake_run(&g, 0u);
    check(has("CUT 2 3 6 7 10 11 14 15"), "barrier: CUT lists the eight nodes of the right half");
    check(has("GROUP (gateway): 0 1 4 5 8 9 12 13 GW") && has("GROUP (cut off): 2 3 6 7 10 11 14 15"), "barrier: two groups");
    check(has("ALARM based on 0 10 11; cut off 10 11") && has("  node 0 hops 1: 0 GW") && !has("node 10 hops") && has("WARNING"),
          "why: the alarm's nodes, the cut-off ones named, and a warning");
    check(has("ROUTE not reached"), "route to a node cut off: not reached");

    /* 3. the barrier goes away */
    fake_out_clear(); send_reports(&field, 0u); fake_run(&g, PERIOD);
    check(has("JOINED 2 3 6 7 10 11 14 15") && !has("CUT"), "the barrier lifted: JOINED, once");
    fake_out_clear(); fake_type("why"); fake_run(&g, 0u);
    check(has("ALARM based on 0 10 11; cut off -") && has("  node 11 hops 3: 11 3 1 GW") && !has("WARNING"),
          "why: every alarm node with its route");

    /* 4. a node goes silent: its report ages out after 3 periods, and its links with it */
    fake_out_clear();
    for (int k = 0; k < 4; k++) { send_reports(&field, BIT(0)); fake_run(&g, PERIOD); }
    fake_type("route 4"); fake_type("mesh"); fake_run(&g, 0u);
    check(count("CUT 0\n") == 1 && !has("NODE 0 ") && has("ROUTE 4 GW") && has("MESH one-way 7"),
          "node 0 silent: its report ages out after 3 periods: CUT 0 once; its neighbours' reports of it are one-way now");
    send_reports(&field, 0u); fake_out_clear(); fake_run(&g, PERIOD);
    check(has("JOINED 0\n") && !has("CUT"), "node 0 reports again: JOINED 0");

    /* 5. random meshes: the console's groups and routes against the library */
    int ok = 1;
    for (int t = 0; t < 300 && ok; t++) {
        mesh_t r; uint32_t h[MESH_N] = { 0 };
        for (uint8_t i = 0; i < MESH_N; i++) for (uint8_t j = 0; j < MESH_N; j++) if (i != j && rnd() % 100u < 12u) h[i] |= BIT(j);
        mesh_init(&r); for (uint8_t v = 0; v < MESH_N; v++) mesh_report(&r, v, h[v], 0u, 0u);
        fake_reset(0u); mesh_gw_init(&g, &io_fake, PERIOD); send_reports(&r, 0u); fake_type("rebuild"); fake_type("groups"); fake_run(&g, 0u);
        (void)mesh_links(&r); uint8_t hh[MESH_N], pp[MESH_N]; uint32_t reach = mesh_bfs(&r, GW, hh, pp);
        char want[128], *p = want; p += sprintf(p, "GROUP (gateway):");
        for (uint8_t v = 0; v < MESH_N; v++) if (reach & BIT(v)) p += (v == GW) ? sprintf(p, " GW") : sprintf(p, " %u", v);
        ok = has(want);
        for (uint8_t v = 0; v < 16u && ok; v++) {
            fake_out_clear(); char c[16]; snprintf(c, sizeof c, "route %u", v); fake_type(c); fake_run(&g, 0u);
            int hops = -1; for (const char *q = strstr(fake_out, "ROUTE"); q && *q && *q != '\n'; q++) if (*q == ' ') hops++;
            ok = (reach & BIT(v)) ? hops == hh[v] : has("not reached");
        }
    }
    check(ok, "300 random meshes: the gateway's group and every route length match a walk from the gateway");

    /* 6. wrong input, and the clock that wraps */
    fake_reset(0xFFFFF000u); mesh_gw_init(&g, &io_fake, PERIOD);
    fake_type("nbr 17 3"); fake_type("nbr 3 xyz"); fake_type("alarm 1FFFF"); fake_type("route 16"); fake_type("hello");
    fake_run(&g, 0u);
    check(count("ERR") == 4 && has("? nbr alarm"), "wrong input: four ERR lines and the list of commands");
    send_reports(&field, 0u); fake_run(&g, 30000u);
    check(g.rebuilds == 3u && count("JOINED") == 1, "the clock wraps: one rebuild per period, no flood");

    printf("mesh table harness: %d of %d checks passed\n", checks - fails, checks);
    printf("sizeof(meshgw_t) = %zu bytes: reports and links %zu, results %zu, the rest %zu\n", sizeof g, sizeof g.m,
           sizeof g.hops + sizeof g.via + sizeof g.tree + sizeof g.uf + sizeof g.reached,
           sizeof g - sizeof g.m - (sizeof g.hops + sizeof g.via + sizeof g.tree + sizeof g.uf + sizeof g.reached));
    return fails != 0;
}
