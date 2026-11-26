/* Chapter 8 labs — the "Your turn" functions (src/your_turn.c). */
#ifndef YOUR_TURN_H
#define YOUR_TURN_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "hashcrc.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Lab 8.1: a set of node numbers 0..31 as one 32-bit word (the number is the bit index).
 *          Returns true if 'num' was already in the set; then puts it in the set. */
bool     heard_mine(uint32_t *heard, uint8_t num);

/* Lab 8.2: hash a 64-bit radio address (two 32-bit words) to 'bits' bits (1..31).
 *          Every bit of both words must count: no two-word pattern may crowd the slots. */
uint32_t hash_id64_mine(uint32_t lo, uint32_t hi, unsigned bits);

/* Lab 8.3: rebuild the node table in place: the same keys and values, no tombstones. */
void     ht_rebuild_mine(ht_t *t);

/* Lab 8.4: draw random values of 'bits' bits (1..16) until one repeats; return the number of draws
 *          (the repeat included). Use xorshift32(seed) for the random numbers. */
static inline uint32_t xorshift32(uint32_t *s) { *s ^= *s << 13; *s ^= *s >> 17; *s ^= *s << 5; return *s; }
uint32_t draws_to_repeat_mine(uint32_t *seed, unsigned bits);


#ifdef __cplusplus
}
#endif
#endif
