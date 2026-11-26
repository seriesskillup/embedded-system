/* P5.05 — Whole packets through a byte ring. Write your solution here (see README.md). */
#include "problem.h"

bool fr_put(frame_ring_t *r, const uint8_t *p, uint8_t n)
{
    (void)r; (void)p; (void)n;
    return false;                                             /* your code */
}

size_t fr_get(frame_ring_t *r, uint8_t *out, size_t cap)
{
    (void)r; (void)out; (void)cap;
    return 0;                                                 /* your code */
}
