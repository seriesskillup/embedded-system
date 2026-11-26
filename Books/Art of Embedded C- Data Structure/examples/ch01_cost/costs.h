/* Chapter 1 — the memory cost model: small examples of each cost.
 *   §1.2  how work grows: a linear search and a binary search (the lower bound), with their comparisons
 *   §1.3  static, stack and heap: a bump arena for start-up, and a pool of fixed blocks (Chapter 7 builds the full one)
 *   §1.4  alignment, padding and field order: the node record in two orders (sizes checked by _Static_assert)
 *   §1.5  const tables in flash: a table of 21 calibration points
 * No malloc. Host-test and target. */
#ifndef COSTS_H
#define COSTS_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* §1.2 */
size_t lin_find(const uint32_t *a, size_t n, uint32_t key, uint32_t *cmp);     /* the index of key, or n */
size_t lower_bound32(const uint32_t *a, size_t n, uint32_t key, uint32_t *cmp); /* the first index with a[i] >= key */

/* §1.3 a bump arena: memory handed out once, at start-up, never freed one by one */
typedef struct { uint8_t *base; size_t size, used; } arena_t;
void  arena_init(arena_t *a, void *mem, size_t size);
void *arena_alloc(arena_t *a, size_t n);           /* aligned to 4; NULL when it does not fit */

/* §1.3 a pool of fixed blocks: free in any order, never fragments */
#define POOL_BLOCKS 64u
#define POOL_BLOCK  32u
typedef struct { uint8_t mem[POOL_BLOCKS][POOL_BLOCK]; uint8_t next[POOL_BLOCKS]; uint8_t head, used, used_max; } pool32_t;
void  pool_init(pool32_t *p);
void *pool_get(pool32_t *p);                       /* NULL when all blocks are in use */
void  pool_put(pool32_t *p, void *b);

/* §1.4 the node record of Chapter 8 in two field orders */
typedef struct { uint8_t used; uint32_t id; uint8_t has_seq; uint32_t last_ms; uint16_t last_seq; } rec_mixed_t;
typedef struct { uint32_t id; uint32_t last_ms; uint16_t last_seq; uint8_t used, has_seq; } rec_sorted_t;
uint32_t rec_sorted_id(const rec_sorted_t *r);  /* one aligned load */

/* §1.5 a calibration table: 21 ADC values, in flash */
#define NTC_POINTS 21u
extern const uint16_t ntc_adc_flash[NTC_POINTS];
uint32_t table_sum(const uint16_t *t, size_t n);    /* reads every entry: the cost of a table read */

#ifdef __cplusplus
}
#endif
#endif
