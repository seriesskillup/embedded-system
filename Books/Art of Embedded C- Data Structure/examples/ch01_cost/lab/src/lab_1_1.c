/* Lab 1.1 (§1.2) — how a search grows.
 * A sorted table of node IDs of 16, 64, 256 and 1 024 entries. For each size: the cycles of a linear search and of
 * a binary search (the lower bound), for a key near the start and for a key that is not there (the worst case).
 * Your turn: a binary search that returns the index of the key, or n.
 */
#include <AecBench.h>
#include "costs.h"
#include "your_turn.h"
#include "labs.h"

static uint32_t ids[1024];

void lab_1_1(void)
{
    for (uint32_t i = 0; i < 1024u; i++) ids[i] = 0x2F31A000u + 16u * i;
    static const uint32_t ns[] = { 16, 64, 256, 1024 };
    bench_println("Lab 1.1: cycles of one search (n, linear: first entry / absent, binary: absent)");
    uint32_t c;
    for (int k = 0; k < 4; k++) {
        size_t n = ns[k];
        bench_print("  n = "); bench_print_u32((uint32_t)n); bench_println("");
        BENCH("    linear, the first entry   ", { c = 0; g_sink = (uint32_t)lin_find(ids, n, ids[0], &c); });
        BENCH("    linear, absent (worst)    ", { c = 0; g_sink = (uint32_t)lin_find(ids, n, 1u, &c); });
        BENCH("    binary, absent (worst)    ", { c = 0; g_sink = (uint32_t)lower_bound32(ids, n, 0xFFFFFFFFu, &c); });
    }
    bench_println("Your turn: bin_find_mine");
    int ok = 1;
    for (size_t n = 0; n <= 1024u && ok; n += 7u)
        for (size_t i = 0; i < n && ok; i += 3u) ok = bin_find_mine(ids, n, ids[i]) == i && bin_find_mine(ids, n, ids[i] + 1u) == n;
    bench_println(ok ? "  every key found, every absent key gives n: correct" : "  WRONG (want the index of the key, or n)");
    BENCH("  bin_find_mine, n = 1 024, absent", { g_sink = (uint32_t)bin_find_mine(ids, 1024, 1u); });
}
