/* Lab 12.1 (§12.2) — the mesh in bits, in bytes, in rows.
 * The sample field (16 nodes on a 4 x 4 grid, the gateway beside node 0) in three forms: the bit matrix of
 * mesh_t, a byte matrix of costs, and compressed rows (CSR). Part a: RAM. Part b: the cycles of the degree of a node,
 * the common neighbours of two nodes, the links from the reports, and a walk from the gateway. Part c: a walk over
 * 32-bit node IDs with a list or the hash set of Chapter 8 as the set of nodes already visited.
 * Your turn: the one-way reports of a node.
 */
#include <AecBench.h>
#include "graphs.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

static mesh_t m; static mesh8_t b; static meshcsr_t c;
static idlink_t il[MESH_EMAX]; static uint8_t nl;

void lab_12_1(void)
{
    field_mesh(&m); mesh8_from(&b, &m); csr_from(&c, &m);
    bench_println("Lab 12.1a: RAM of the links of the field (60 links)");
    bench_print("  bit matrix "); bench_print_u32(sizeof m.link); bench_print(" B, with the reports ");
    bench_print_u32(sizeof m); bench_print(" B; byte matrix "); bench_print_u32(sizeof b);
    bench_print(" B; CSR "); bench_print_u32(MESH_N + 1u + 2u * c.m); bench_println(" B");

    bench_println("Lab 12.1b: cycles");
    uint32_t ops; uint8_t hops[MESH_N], par[MESH_N];
    BENCH("  degree of 5: popcount           ", { g_sink = pop32(m.link[5]); });
    BENCH("  degree of 5: 17 bytes            ", { ops = 0; g_sink = mesh8_degree(&b, 5, &ops); });
    BENCH("  common of 5, 10: AND + popcount  ", { g_sink = pop32(m.link[5] & m.link[10]); });
    BENCH("  common of 5, 10: 17 byte pairs   ", { ops = 0; g_sink = mesh8_common(&b, 5, 10, &ops); });
    BENCH("  common of 5, 10: CSR merge       ", { ops = 0; g_sink = csr_common(&c, 5, 10, &ops); });
    BENCH("  links from the reports           ", { g_sink = mesh_links(&m); });
    BENCH("  walk from the gateway (bits)     ", { g_sink = mesh_bfs(&m, GW, hops, par); });

    bench_println("Lab 12.1c: a walk over 32-bit IDs");
    nl = 0;
    for (uint8_t i = 0; i < MESH_N; i++) for (uint8_t j = (uint8_t)(i + 1u); j < MESH_N; j++)
        if (m.link[i] & BIT(j)) { il[nl].a = 0x2F31A000u + 16u * i; il[nl].b = 0x2F31A000u + 16u * j; nl++; }
    uint32_t start = 0x2F31A000u + 16u * GW;
    BENCH("  seen IDs in a list               ", { ops = 0; g_sink = walk_ids_list(il, nl, start, &ops); });
    BENCH("  seen IDs in the hash set         ", { ops = 0; g_sink = walk_ids_hash(il, nl, start, &ops); });

    bench_println("Your turn: the one-way reports");
    int ok = oneway_mine(&m, 15) == BIT(10);
    for (uint8_t v = 0; v < MESH_N; v++) if (v != 15u) ok = ok && oneway_mine(&m, v) == 0u;
    bench_println(ok ? "  node 15 hears 10, 10 does not hear 15; no other: correct" : "  WRONG (want: 15 -> {10}, every other vertex: none)");
    BENCH("  oneway_mine(15)                  ", { g_sink = oneway_mine(&m, 15); });
}
