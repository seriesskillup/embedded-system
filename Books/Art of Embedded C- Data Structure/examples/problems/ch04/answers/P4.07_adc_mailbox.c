/* P4.07 — sample answer. Try the problem first! */
#include "../P4.07_adc_mailbox/problem.h"

bool pair_put(pair_box_t *b, int16_t t, uint16_t mv)
{
    if (b->full) { b->skipped++; return false; }                  /* the main loop owns the box */
    b->temp_dC = t;
    b->supply_mv = mv;
    COMPILER_BARRIER();                                           /* the data before the flag */
    b->full = 1u;
    return true;
}

bool pair_take(pair_box_t *b, int16_t *t, uint16_t *mv)
{
    if (!b->full) return false;
    COMPILER_BARRIER();                                           /* the data only after the flag */
    *t = b->temp_dC;
    *mv = b->supply_mv;
    COMPILER_BARRIER();                                           /* the copy before the box goes back */
    b->full = 0u;
    return true;
}
