/* Chapter 8 labs — YOUR TURN.
 * This is the only file you change for the lab tasks. Each function starts as a simple version,
 * so the sketch builds and runs as it is. The menu measures your version next to the others.
 * Sample answers, with the reason for each result: the Lab Manual of Chapter 8
 * (Rev-0/Lab-Manual/ch-8_lab-manual.md).
 * No board yet? pc/check_your_turn.c checks on the PC that your functions give the right results.
 */
#include "your_turn.h"

/* ---- Lab 8.1, your turn: a bit per node number ---- */
bool heard_mine(uint32_t *heard, uint8_t num)
{
    (void)heard; (void)num;
    return false;                                  /* replace: test the bit, then set it */
}

/* ---- Lab 8.2, your turn: hash both words ---- */
uint32_t hash_id64_mine(uint32_t lo, uint32_t hi, unsigned bits)
{
    (void)hi;
    return hash_mix32(lo, bits);                   /* the high word is ignored: replace */
}

/* ---- Lab 8.3, your turn: remove the tombstones ---- */
void ht_rebuild_mine(ht_t *t)
{
    (void)t;                                       /* replace: keep the keys, drop the tombstones */
}

/* ---- Lab 8.4, your turn: how many draws until a repeat? ---- */
uint32_t draws_to_repeat_mine(uint32_t *seed, unsigned bits)
{
    (void)seed;
    return 1u << (bits - 1u);                      /* the usual guess, m / 2: replace with a simulation */
}
