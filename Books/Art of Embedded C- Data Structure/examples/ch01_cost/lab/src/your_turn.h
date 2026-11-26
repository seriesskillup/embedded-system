/* Chapter 1 labs — the "Your turn" functions (src/your_turn.c). */
#ifndef YOUR_TURN_H
#define YOUR_TURN_H
#include <stddef.h>
#include <stdint.h>
#include "costs.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Lab 1.1: the index of key in the sorted array a[0..n), or n, in O(log n) */
size_t bin_find_mine(const uint32_t *a, size_t n, uint32_t key);
/* Lab 1.2: the number of free blocks of the pool, by walking its free list */
unsigned pool_free_mine(const pool32_t *p);
/* Lab 1.3: the size of a struct whose fields have the sizes sz[0..n) (1, 2 or 4 bytes), in that order,
 * each aligned to its own size, the whole padded to its largest alignment: what sizeof gives */
size_t struct_size_mine(const uint8_t *sz, size_t n);
#ifdef __cplusplus
}
#endif
#endif
