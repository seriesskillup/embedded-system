/* P4.07 — Hand over a pair of readings. Write your solution here (see README.md). */
#include "problem.h"

bool pair_put(pair_box_t *b, int16_t t, uint16_t mv)
{
    b->temp_dC = t; b->supply_mv = mv; b->full = 1u;          /* your code */
    return true;
}

bool pair_take(pair_box_t *b, int16_t *t, uint16_t *mv)
{
    *t = b->temp_dC; *mv = b->supply_mv; b->full = 0u;        /* your code */
    return true;
}
