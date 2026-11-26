/* Lab 12.2 (§12.3) — groups that join.
 * Part a: 200 random meshes: the groups by union-find and by a walk from every vertex: the same groups? cycles.
 * Part b: 16 unions along a chain with no balance and with union by size: the deepest vertex, and the cycles of a find.
 * Part c: the field with a barrier between columns 1 and 2.
 * Your turn: the set of the vertices of one group.
 */
#include <AecBench.h>
#include "graphs.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

static uint32_t rs = 12u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static mesh_t m; static uf_t u; static ufn_t n;

void lab_12_2(void)
{
    bench_println("Lab 12.2a: 200 random meshes, groups by union-find and by a walk");
    int same = 1; uint8_t label[MESH_N];
    for (int t = 0; t < 200; t++) {
        mesh_init(&m);
        for (uint8_t i = 0; i < MESH_N; i++) { uint32_t h = 0; for (uint8_t j = 0; j < MESH_N; j++) if (i != j && rnd() % 100u < 12u) h |= BIT(j); mesh_report(&m, i, h, 0, 0); }
        (void)mesh_links(&m);
        uint8_t g1 = mesh_groups(&m, &u), g2 = groups_by_walk(&m, label);
        for (uint8_t a = 0; a < MESH_N; a++) for (uint8_t b = 0; b < MESH_N; b++)
            same = same && ((uf_find(&u, a) == uf_find(&u, b)) == (label[a] == label[b]));
        same = same && g1 == g2;
    }
    bench_println(same ? "  the same groups in all 200" : "  DIFFERENT");
    BENCH("  union-find over all links    ", { g_sink = mesh_groups(&m, &u); });
    BENCH("  a walk from every vertex     ", { g_sink = groups_by_walk(&m, label); });

    bench_println("Lab 12.2b: 16 unions along a chain");
    uint32_t steps = 0;
    ufn_init(&n); for (uint8_t i = 1; i < MESH_N; i++) (void)ufn_union(&n, (uint8_t)(i - 1u), i, &steps);
    uf_init(&u, MESH_N); for (uint8_t i = 1; i < MESH_N; i++) (void)uf_union(&u, (uint8_t)(i - 1u), i);
    bench_print("  deepest: no balance "); bench_print_u32(uf_max_depth(n.parent));
    bench_print(", union by size "); bench_print_u32(uf_max_depth(u.parent)); bench_println("");
    BENCH("  find(0), no balance          ", { steps = 0; g_sink = ufn_find(&n, 0, &steps); });
    BENCH("  find(0), union by size       ", { g_sink = uf_find(&u, 0); });

    bench_println("Lab 12.2c: a barrier between columns 1 and 2");
    field_mesh(&m); field_cut(&m);
    bench_print("  groups "); bench_print_u32(mesh_groups(&m, &u)); bench_println("");

    bench_println("Your turn: the group of a vertex");
    uint32_t a = group_of_mine(&u, GW), b = group_of_mine(&u, 15);
    int ok = a == (BIT(0) | BIT(1) | BIT(4) | BIT(5) | BIT(8) | BIT(9) | BIT(12) | BIT(13) | BIT(GW))
          && b == (BIT(2) | BIT(3) | BIT(6) | BIT(7) | BIT(10) | BIT(11) | BIT(14) | BIT(15));
    bench_println(ok ? "  the gateway's group and node 15's group: correct" : "  WRONG (want: {0 1 4 5 8 9 12 13 GW} and {2 3 6 7 10 11 14 15})");
    BENCH("  group_of_mine(GW)            ", { g_sink = group_of_mine(&u, GW); });
}
