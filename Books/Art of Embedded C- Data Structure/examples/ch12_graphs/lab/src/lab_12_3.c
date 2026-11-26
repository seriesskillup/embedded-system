/* Lab 12.3 (§12.4) — three ways to reach every node.
 * The settings broadcast on the sample field: flooding, the tree of fewest hops (a walk from the gateway), and the
 * tree of least cost (Kruskal with union-find). For each: senders, the cost of its links, the deepest node.
 * Part b: the cycles of each tree. Your turn: the depth of a tree.
 */
#include <AecBench.h>
#include "graphs.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

static mesh_t m; static medge_t e[MESH_EMAX];

static uint8_t depth(const uint8_t *p)
{
    uint8_t best = 0;
    for (uint8_t v = 0; v < MESH_N; v++) { uint8_t d = 0; for (uint8_t x = v; p[x] != M_NONE; x = p[x]) d++; if (d > best) best = d; }
    return best;
}

void lab_12_3(void)
{
    field_mesh(&m);
    uint8_t hops[MESH_N], par[MESH_N], mp[MESH_N], s; uint16_t rx;
    uint32_t r = mesh_bfs(&m, GW, hops, par);
    uint16_t mc = mesh_mst(&m, e, mp);
    flood(&m, &s, &rx);
    bench_println("Lab 12.3a: the settings broadcast on the field");
    bench_print("  flooding:               "); bench_print_u32(s); bench_print(" sends, "); bench_print_u32(rx); bench_println(" receptions");
    bench_print("  tree of fewest hops:    "); bench_print_u32(tree_senders(par, r)); bench_print(" senders, cost ");
    bench_print_u32(tree_cost(&m, par)); bench_print(", deepest "); bench_print_u32(depth(par)); bench_println("");
    bench_print("  tree of least cost:     "); bench_print_u32(tree_senders(mp, r)); bench_print(" senders, cost ");
    bench_print_u32(mc); bench_print(", deepest "); bench_print_u32(depth(mp)); bench_println("");

    bench_println("Lab 12.3b: cycles");
    BENCH("  tree of fewest hops (walk)  ", { g_sink = mesh_bfs(&m, GW, hops, par); });
    BENCH("  tree of least cost (Kruskal)", { g_sink = mesh_mst(&m, e, mp); });

    bench_println("Your turn: the depth of a tree");
    int ok = tree_depth_mine(par) == 4u && tree_depth_mine(mp) == 7u;
    bench_println(ok ? "  fewest hops 4, least cost 7: correct" : "  WRONG (want 4 and 7)");
}
