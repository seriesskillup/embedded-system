/* Lab 1.2 (§1.3) — a heap that fragments, a pool that does not.
 * Packets of 10 to 26 bytes and log lines of 40 to 64 bytes are allocated and freed in random order, 20 000 times,
 * in a first-fit heap of 2 048 bytes (contrast.c) and, for the packets, in a pool of 64 blocks of 32 bytes.
 * Prints the failures, the failures with enough free bytes in pieces, the smallest "largest free block", and the
 * cycles of the slowest allocation. Your turn: count the free blocks of the pool.
 */
#include <AecBench.h>
#include "costs.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

static ffheap_t h; static pool32_t pool;
static void *held[128];
static uint32_t rs = 9u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

void lab_1_2(void)
{
    ff_init(&h); pool_init(&pool);
    unsigned nh = 0; uint32_t fails = 0, frag = 0, worst = 0; size_t smallest = FF_SIZE;
    bench_println("Lab 1.2a: 20 000 random allocations and frees in a first-fit heap of 2 048 bytes");
    for (int t = 0; t < 20000; t++) {
        if (nh < 20u || (nh < 100u && rnd() % 100u < 50u)) {
            size_t n = (rnd() % 8u == 0u) ? 40u + rnd() % 25u : 10u + rnd() % 17u;
            uint32_t t0 = systick_now(); void *b = ff_alloc(&h, n); uint32_t dt = systick_cycles(t0, systick_now());
            if (dt > worst) worst = dt;
            if (!b) { fails++; if (ff_free_total(&h) >= n + 4u) frag++; } else held[nh++] = b;
            size_t lg = ff_largest(&h); if (lg < smallest) smallest = lg;
        } else if (nh) { unsigned k = rnd() % nh; ff_free(&h, held[k]); held[k] = held[--nh]; }
    }
    bench_print("  failed "); bench_print_u32(fails); bench_print(", with enough free bytes in pieces "); bench_print_u32(frag);
    bench_print("; largest free block fell to "); bench_print_u32((uint32_t)smallest); bench_print(" B; slowest ff_alloc ");
    bench_print_u32(worst); bench_println(" cycles");

    bench_println("Lab 1.2b: one get and put");
    void *b;
    BENCH("  pool_get + pool_put          ", { b = pool_get(&pool); pool_put(&pool, b); });
    ff_init(&h);
    BENCH("  ff_alloc + ff_free (empty)   ", { b = ff_alloc(&h, 20); ff_free(&h, b); });

    bench_println("Your turn: the free blocks of the pool");
    pool_init(&pool); void *x[10];
    for (int i = 0; i < 10; i++) x[i] = pool_get(&pool);
    pool_put(&pool, x[3]); pool_put(&pool, x[7]);
    bench_println(pool_free_mine(&pool) == POOL_BLOCKS - 8u ? "  56 of 64 free: correct" : "  WRONG (want 56)");
}
