/* Chapter 1 — the memory cost model (see costs.h). */
#include <stddef.h>
#include "costs.h"

/* §1.4: the sizes are part of the design: the build fails if they change */
_Static_assert(sizeof(rec_sorted_t) == 12u, "the node record must stay 12 bytes (Chapter 8)");
_Static_assert(offsetof(rec_sorted_t, last_seq) == 8u, "last_seq at offset 8");
_Static_assert(sizeof(rec_mixed_t) == 20u, "the mixed order pads to 20 bytes on a 32-bit target");

uint32_t rec_sorted_id(const rec_sorted_t *r) { return r->id; }

size_t lin_find(const uint32_t *a, size_t n, uint32_t key, uint32_t *cmp)
{
    for (size_t i = 0; i < n; i++) { (*cmp)++; if (a[i] == key) return i; }
    return n;
}

size_t lower_bound32(const uint32_t *a, size_t n, uint32_t key, uint32_t *cmp)
{
    size_t lo = 0, hi = n;                       /* the answer is in [lo, hi] */
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2u;
        (*cmp)++;
        if (a[mid] < key) lo = mid + 1u; else hi = mid;
    }
    return lo;
}

void arena_init(arena_t *a, void *mem, size_t size) { a->base = (uint8_t *)mem; a->size = size; a->used = 0; }

void *arena_alloc(arena_t *a, size_t n)
{
    size_t at = (a->used + 3u) & ~(size_t)3u;    /* round up to a multiple of 4 */
    if (n > a->size || at > a->size - n) return NULL;
    a->used = at + n;
    return a->base + at;
}

void pool_init(pool32_t *p)
{
    for (uint8_t i = 0; i < POOL_BLOCKS; i++) p->next[i] = (uint8_t)(i + 1u);   /* every block is free, in order */
    p->head = 0; p->used = 0; p->used_max = 0;
}

void *pool_get(pool32_t *p)
{
    if (p->head >= POOL_BLOCKS) return NULL;
    uint8_t b = p->head;
    p->head = p->next[b];                         /* take the first free block */
    if (++p->used > p->used_max) p->used_max = p->used;
    return p->mem[b];
}

void pool_put(pool32_t *p, void *blk)
{
    uint8_t b = (uint8_t)(((uint8_t *)blk - &p->mem[0][0]) / POOL_BLOCK);
    p->next[b] = p->head;                         /* it becomes the first free block */
    p->head = b;
    p->used--;
}

const uint16_t ntc_adc_flash[NTC_POINTS] = {
    420, 532, 662, 812, 980, 1172, 1380, 1598, 1822, 2048, 2267,
    2476, 2672, 2851, 3013, 3157, 3283, 3394, 3490, 3572, 3642 };     /* the box thermometer's table (Chapter 3) */

uint32_t table_sum(const uint16_t *t, size_t n)
{
    uint32_t s = 0;
    for (size_t i = 0; i < n; i++) s += t[i];
    return s;
}
