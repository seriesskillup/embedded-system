/* P5.01 — A byte ring buffer for a UART. Write your solution here (see README.md). */
#include "problem.h"

bool rb_put(rb_t *r, uint8_t b)
{
    (void)r; (void)b;
    return false;                           /* your code */
}

bool rb_get(rb_t *r, uint8_t *b)
{
    (void)r; (void)b;
    return false;                           /* your code */
}

uint32_t rb_count(const rb_t *r)
{
    (void)r;
    return 0u;                              /* your code */
}
