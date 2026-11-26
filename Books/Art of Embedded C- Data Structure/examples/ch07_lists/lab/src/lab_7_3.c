/* Lab 7.3 (§7.4) — a fixed-block pool against malloc, for the 32-byte packets of a radio gateway.
 * a) cycles of one allocation + one free, min and max: the pool, then malloc on a heap with gaps;
 * b) 10 minutes of simulated traffic in steps of 1 ms: blocks in use, the low-water mark, failures;
 * c) your two pools (16 and 64 bytes).
 */
#include <stdlib.h>
#include <AecBench.h>
#include "lists.h"
#include "your_turn.h"

static pool_t g_pool;
static uint32_t lcg(uint32_t *s) { *s = *s * 1664525u + 1013904223u; return *s >> 8; }

static void stress(uint32_t percent)
{
    static void *blk[POOL_BLOCKS];
    static uint32_t until[POOL_BLOCKS];
    uint32_t s = 99u, fails = 0, steps = 600000u;          /* 600 000 steps of 1 ms = 10 minutes */
    pool_init(&g_pool);
    for (unsigned k = 0; k < POOL_BLOCKS; k++) blk[k] = NULL;
    for (uint32_t t = 0; t < steps; t++) {
        for (unsigned k = 0; k < POOL_BLOCKS; k++)          /* free the blocks whose lifetime is over */
            if (blk[k] != NULL && until[k] == t) { (void)pool_free(&g_pool, blk[k]); blk[k] = NULL; }
        if (lcg(&s) % 100u < percent) {                     /* a packet arrives */
            void *p = pool_alloc(&g_pool);
            if (p == NULL) { fails++; continue; }
            for (unsigned k = 0; k < POOL_BLOCKS; k++)
                if (blk[k] == NULL) { blk[k] = p; until[k] = t + 1u + lcg(&s) % 8u; break; }
        }
    }
    bench_print("  ");  bench_print_u32(percent);  bench_print(" % of the steps allocate:\tfree_min ");
    bench_print_u32(g_pool.free_min);  bench_print(" of 8\tfailures ");  bench_print_u32(fails);  bench_println("");
}

void lab_7_3(void)
{
    bench_println("Lab 7.3a: one allocation + one free of 32 bytes (cycles)");
    pool_init(&g_pool);
    BENCH("  pool_alloc + pool_free     ", { void *p = pool_alloc(&g_pool); g_sink = (uint32_t)(uintptr_t)p; (void)pool_free(&g_pool, p); });
    static void *keep[40];
    uint32_t s = 5u;
    for (int i = 0; i < 40; i++) keep[i] = malloc(8u + lcg(&s) % 89u);     /* mixed sizes 8..96 */
    for (int i = 0; i < 40; i += 2) { free(keep[i]); keep[i] = NULL; }      /* every second one: gaps */
    BENCH("  malloc(32) + free (gaps)   ", { void *p = malloc(32u); g_sink = (uint32_t)(uintptr_t)p; free(p); });
    for (int i = 1; i < 40; i += 2) free(keep[i]);

    bench_println("Lab 7.3b: 10 minutes of simulated traffic, lifetime 1..8 ms, pool of 8 blocks");
    stress(50u);  stress(60u);  stress(80u);

    bench_println("Your turn: two pools, 16 and 64 bytes");
    pools2_init_mine();
    void *a = pools2_alloc_mine(10u), *b = pools2_alloc_mine(40u), *c64 = pools2_alloc_mine(64u), *d = pools2_alloc_mine(65u);
    bench_print("  10 B -> ");  bench_println(a != NULL ? "a block" : "NULL (wrong)");
    bench_print("  40 B -> ");  bench_println(b != NULL ? "a block" : "NULL (wrong)");
    bench_print("  64 B -> ");  bench_println(c64 != NULL ? "a block" : "NULL (wrong)");
    bench_print("  65 B -> ");  bench_println(d == NULL ? "NULL (right: too large)" : "a block (wrong)");
    bench_print("  free twice -> ");
    bench_println(pools2_free_mine(a) && !pools2_free_mine(a) ? "refused the second time (right)" : "WRONG");
    (void)pools2_free_mine(b);  (void)pools2_free_mine(c64);
    BENCH("  pools2 alloc + free (40 B) ", { void *p = pools2_alloc_mine(40u); g_sink = (uint32_t)(uintptr_t)p; (void)pools2_free_mine(p); });
}
