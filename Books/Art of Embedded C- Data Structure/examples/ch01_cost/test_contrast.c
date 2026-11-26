/* Chapter 1 — the numbers of the design-choice tables.
 * gcc -std=c17 -Wall -Wextra test_contrast.c costs.c contrast.c -o tc && ./tc
 */
#include <stdio.h>
#include <string.h>
#include "costs.h"
#include "contrast.h"

static uint32_t rs = 2026u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    /* §1.2 the comparisons of a search, for the gateway's sorted table of node IDs */
    static uint32_t a[4096]; for (uint32_t i = 0; i < 4096u; i++) a[i] = 0x2F31A000u + 16u * i;
    const size_t ns[] = { 16, 256, 4096 };
    for (int k = 0; k < 3; k++) {
        size_t n = ns[k]; uint64_t sum = 0; uint32_t worst_l = 0, worst_b = 0;
        for (size_t i = 0; i < n; i++) {
            uint32_t c1 = 0, c2 = 0;
            (void)lin_find(a, n, a[i], &c1); (void)lower_bound32(a, n, a[i], &c2);
            sum += c1; if (c1 > worst_l) worst_l = c1; if (c2 > worst_b) worst_b = c2;
        }
        uint32_t c = 0; (void)lin_find(a, n, 1u, &c);   /* a key that is not there */
        printf("1.2 n = %4zu: linear average %.1f, worst %u (absent %u); binary worst %u\n", n, (double)sum / (double)n, worst_l, c, worst_b);
    }

    /* §1.3 packets of 10 to 26 bytes (Chapter 8) and log lines of 40 to 64 bytes, 100 000 random allocations and frees,
     * about 60 blocks held at a time: a first-fit heap of 2 048 bytes, and a pool of 64 blocks of 32 bytes for the packets */
    static ffheap_t h; ff_init(&h);
    static pool32_t pool; pool_init(&pool);
    void *held[256]; size_t sz[256]; unsigned nh = 0;
    uint32_t fails = 0, frag_fails = 0, ops = 0; size_t worst_largest = FF_SIZE;
    for (int t = 0; t < 100000; t++) {
        bool get = nh < 20u || (nh < 100u && rnd() % 100u < 50u);
        if (get) {
            size_t n = (rnd() % 8u == 0u) ? 40u + rnd() % 25u : 10u + rnd() % 17u;
            void *b = ff_alloc(&h, n); ops++;
            if (!b) { fails++; if (ff_free_total(&h) >= n + 4u) frag_fails++; }
            else { held[nh] = b; sz[nh] = n; nh++; }
            size_t lg = ff_largest(&h); if (lg < worst_largest) worst_largest = lg;
        } else if (nh) { unsigned k = rnd() % nh; ff_free(&h, held[k]); held[k] = held[nh - 1u]; sz[k] = sz[nh - 1u]; nh--; }
    }
    printf("1.3 first-fit heap, 2 048 B: %u of %u allocations failed, %u of them with enough free bytes in pieces; "
           "the largest free block fell to %zu B; the worst search walked %u blocks\n", fails, ops, frag_fails, worst_largest, h.scans_max);
    uint32_t pfails = 0, pfull = 0, pops = 0; void *ph[64]; unsigned np = 0;
    for (int t = 0; t < 100000; t++) {                    /* the same pattern; every request fits one block */
        if (np < 20u || (np < 100u && rnd() % 100u < 50u)) {
            void *b = pool_get(&pool); pops++;
            if (!b) { pfails++; if (np == POOL_BLOCKS) pfull++; } else ph[np++] = b;
        } else if (np) { unsigned k = rnd() % np; pool_put(&pool, ph[k]); ph[k] = ph[--np]; }
    }
    printf("1.3 pool of 64 x 32 B: %u of %u gets failed, %u of them with all 64 blocks in use\n", pfails, pops, pfull);

    /* §1.4 the node record */
    printf("1.4 node record: mixed order %zu B, sorted by size %zu B, packed %zu B; 16 nodes: %zu B, %zu B, %zu B\n",
           sizeof(rec_mixed_t), sizeof(rec_sorted_t), sizeof(rec_packed_t), 16u * sizeof(rec_mixed_t), 16u * sizeof(rec_sorted_t), 16u * sizeof(rec_packed_t));
    return 0;
}
