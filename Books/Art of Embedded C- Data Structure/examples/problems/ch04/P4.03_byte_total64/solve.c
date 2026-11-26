/* P4.03 — Read the 64-bit byte total. Write your solution here (see README.md). */
#include "problem.h"

uint64_t total_read(const total64_t *t)
{
    uint32_t lo = rd(&t->lo);
    uint32_t hi = rd(&t->hi);                                 /* your code: is this pair always from one moment? */
    return ((uint64_t)hi << 32) | lo;
}
