/* P4.04 — sample answer. Try the problem first! */
#include "../P4.04_timer_extend/problem.h"

uint32_t us32_now(const tim16_t *t)
{
    uint32_t hi; uint16_t lo;
    do {
        hi = rd(&t->ovf);
        lo = t->cnt();
    } while (hi != rd(&t->ovf));                                  /* an overflow in between: read again */
    return (hi << 16) | lo;
}
