/* Chapter 1 — host-test of the small examples.
 * gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_costs.c costs.c contrast.c -o t && ./t
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "costs.h"
#include "contrast.h"

static uint32_t rs = 1u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    /* §1.2 */
    static uint32_t a[4096]; for (uint32_t i = 0; i < 4096u; i++) a[i] = 0x2F31A000u + 16u * i;
    for (int t = 0; t < 2000; t++) {
        size_t n = rnd() % 4097u; uint32_t key = 0x2F31A000u + (rnd() % 70000u), c1 = 0, c2 = 0;
        size_t i = lin_find(a, n, key, &c1), j = lower_bound32(a, n, key, &c2);
        size_t want = 0; while (want < n && a[want] < key) want++;
        assert(j == want);
        assert(i == ((want < n && a[want] == key) ? want : n));
        uint32_t lg = 0; while ((1u << lg) <= n) lg++;
        assert(c2 <= lg);                              /* at most floor(log2 n) + 1 comparisons */
    }
    /* §1.3 the arena */
    static uint8_t mem[100]; arena_t ar; arena_init(&ar, mem, sizeof mem);
    uint8_t *p1 = arena_alloc(&ar, 3), *p2 = arena_alloc(&ar, 8);
    assert(p1 == mem && p2 == mem + 4 && arena_alloc(&ar, 89) == NULL && arena_alloc(&ar, 88) == mem + 12 && arena_alloc(&ar, 1) == NULL);
    /* §1.3 the pool against a model: get and put in random order */
    static pool32_t pool; pool_init(&pool);
    void *held[POOL_BLOCKS]; unsigned nh = 0;
    for (int t = 0; t < 100000; t++) {
        if (rnd() % 2u) { void *b = pool_get(&pool); assert((b != NULL) == (nh < POOL_BLOCKS)); if (b) { for (unsigned k = 0; k < nh; k++) assert(held[k] != b); held[nh++] = b; memset(b, t & 0xFF, POOL_BLOCK); } }
        else if (nh) { unsigned k = rnd() % nh; pool_put(&pool, held[k]); held[k] = held[--nh]; }
        assert(pool.used == nh);
    }
    /* §1.3 the first-fit heap: alloc and free keep it whole */
    static ffheap_t h; ff_init(&h);
    void *q[200]; unsigned nq = 0;
    for (int t = 0; t < 20000; t++) {
        if (rnd() % 2u && nq < 200u) { void *b = ff_alloc(&h, 8u + rnd() % 57u); if (b) q[nq++] = b; }
        else if (nq) { unsigned k = rnd() % nq; ff_free(&h, q[k]); q[k] = q[--nq]; }
    }
    while (nq) ff_free(&h, q[--nq]);
    assert(ff_free_total(&h) == FF_SIZE - 4u && ff_largest(&h) == FF_SIZE - 4u);
    /* §1.4, §1.5 */
    assert(sizeof(rec_sorted_t) == 12u && sizeof(rec_mixed_t) == 20u);
    assert(table_sum(ntc_adc_flash, NTC_POINTS) == table_sum(ntc_adc_ram, NTC_POINTS));
    printf("ch01 tests: all passed\n");
    return 0;
}
