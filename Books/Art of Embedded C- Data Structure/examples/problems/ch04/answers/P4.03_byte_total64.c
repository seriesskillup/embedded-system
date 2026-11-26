/* P4.03 — sample answer. Try the problem first! */
#include "../P4.03_byte_total64/problem.h"

uint64_t total_read(const total64_t *t)
{
    uint32_t hi, lo;
    do {
        hi = rd(&t->hi);
        lo = rd(&t->lo);
    } while (hi != rd(&t->hi));                                   /* the interrupt carried in between: again */
    return ((uint64_t)hi << 32) | lo;
}
