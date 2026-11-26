/* P4.04 — Extend a 16-bit timer to 32 bits. Write your solution here (see README.md). */
#include "problem.h"

uint32_t us32_now(const tim16_t *t)
{
    uint32_t hi = rd(&t->ovf);
    uint16_t lo = t->cnt();                                   /* your code */
    return (hi << 16) | lo;
}
