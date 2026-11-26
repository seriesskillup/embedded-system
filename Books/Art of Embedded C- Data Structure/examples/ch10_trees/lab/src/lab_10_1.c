/* Lab 10.1 (§10.2) — the height of real trees.
 * 200 node IDs of one production batch, 0x2F31A000 + 16 i, put into a binary search tree in three ways:
 * in increasing order (as a batch is installed), in a random order (fixed seed), and built balanced.
 * For each tree: the height, and the cycles of one search for the largest ID and for a missing ID.
 * Then your smallest and largest ID.
 */
#include <AecBench.h>
#include "bst.h"
#include "your_turn.h"
#include "labs.h"

#define N 200u
tree_t g_lab_tree[3];                                  /* also used by Lab 10.2 */
#define tr g_lab_tree
static tkey_t ids[N];

void lab_10_1(void)
{
    bench_println("Lab 10.1: the height of real trees (200 IDs)");
    for (uint32_t i = 0; i < N; i++) ids[i] = 0x2F31A000u + 16u * i;
    tree_init(&tr[0]); for (uint32_t i = 0; i < N; i++) (void)bst_insert(&tr[0], ids[i]);
    tkey_t p[N]; uint32_t seed = 92u;
    for (uint32_t i = 0; i < N; i++) p[i] = ids[i];
    for (uint32_t i = N - 1u; i > 0u; i--) { uint32_t j = lab_rand(&seed) % (i + 1u); tkey_t x = p[i]; p[i] = p[j]; p[j] = x; }
    tree_init(&tr[1]); for (uint32_t i = 0; i < N; i++) (void)bst_insert(&tr[1], p[i]);
    bst_build_balanced(&tr[2], ids, (uint8_t)N);

    static const char *const name[3] = { "  increasing order ", "  random order     ", "  built balanced   " };
    const tkey_t largest = ids[N - 1u], missing = ids[N - 1u] + 1u;
    uint8_t steps;
    for (int k = 0; k < 3; k++) {
        bench_print(name[k]); bench_print("height "); bench_print_u32(tree_height(&tr[k]));
        (void)bst_find(&tr[k], largest, &steps); bench_print("   steps to the largest "); bench_print_u32(steps); bench_println("");
        uint32_t mn, mx;
        AEC_MEASURE(mn, mx, g_sink = bst_find(&tr[k], largest, NULL)); bench_print_row("    find the largest ID       ", mn, mx);
        AEC_MEASURE(mn, mx, g_sink = bst_find(&tr[k], missing, NULL)); bench_print_row("    find a missing ID         ", mn, mx);
    }

    bench_println("Your turn: the smallest and the largest ID (yours / the in-order walk)");
    static tkey_t all[N];
    for (int k = 0; k < 3; k++) {
        tkey_t mn = 0, mx = 0; size_t n = tree_inorder(&tr[k], all, N);
        bool ok = yt_min_max(&tr[k], &mn, &mx);
        bench_print(name[k]);
        if (!ok) { bench_println("yt_min_max returned false"); continue; }
        bench_print_hex(mn); bench_print(" "); bench_print_hex(mx); bench_print("  /  ");
        bench_print_hex(all[0]); bench_print(" "); bench_print_hex(all[n - 1u]); bench_println("");
    }
}
