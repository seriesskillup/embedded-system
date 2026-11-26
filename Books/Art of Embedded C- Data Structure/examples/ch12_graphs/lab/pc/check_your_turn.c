/* Chapter 12 labs — check your "Your turn" functions on the PC, no board needed.
 * It checks that each function gives the RIGHT RESULT. Only the board shows its time.
 *
 *   cd examples/ch12_graphs/lab/pc
 *   gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/graphs.c -o check && ./check
 *
 * In an online compiler, add check_your_turn.c, your_turn.c, your_turn.h, graphs.c and graphs.h to one project.
 */
#include <stdio.h>
#include <string.h>
#include "your_turn.h"

static int fails;
static void report(const char *lab, int ok, const char *hint)
{
    printf("%-44s %s\n", lab, ok ? "correct" : "WRONG");
    if (!ok) { printf("    hint: %s\n", hint); fails++; }
}
static uint32_t rs = 3u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    int ok1 = 1, ok2 = 1, ok3 = 1;
    for (int t = 0; t < 2000; t++) {
        mesh_t m; mesh_init(&m);
        for (uint8_t i = 0; i < MESH_N; i++) { uint32_t h = 0; for (uint8_t j = 0; j < MESH_N; j++) if (i != j && rnd() % 100u < 15u) h |= BIT(j); mesh_report(&m, i, h, 0, 0); }
        (void)mesh_links(&m);
        for (uint8_t v = 0; v < MESH_N && ok1; v++) {
            uint32_t want = 0;
            for (uint8_t j = 0; j < MESH_N; j++) if ((m.heard[v] & BIT(j)) && !(m.heard[j] & BIT(v))) want |= BIT(j);
            ok1 = oneway_mine(&m, v) == want;
        }
        uf_t u; (void)mesh_groups(&m, &u);
        uint8_t hops[MESH_N], par[MESH_N];
        for (uint8_t v = 0; v < MESH_N && ok2; v++) ok2 = group_of_mine(&u, v) == mesh_bfs(&m, v, hops, par);
        medge_t e[MESH_EMAX]; uint8_t tp[MESH_N];
        (void)mesh_mst(&m, e, tp);
        uint8_t best = 0;
        for (uint8_t v = 0; v < MESH_N; v++) { uint8_t d = 0; for (uint8_t x = v; tp[x] != M_NONE; x = tp[x]) d++; if (d > best) best = d; }
        ok3 = ok3 && tree_depth_mine(tp) == best;
    }
    report("Lab 12.1 oneway_mine", ok1, "heard[v] has j, and heard[j] has not v: test bit v of heard[j] for each j of heard[v]");
    report("Lab 12.2 group_of_mine", ok2, "r = uf_find(u, v); add every w with uf_find(u, w) == r");
    report("Lab 12.3 tree_depth_mine", ok3, "for each vertex, climb parent[] until M_NONE and count; keep the largest");
    return fails ? 1 : 0;
}
