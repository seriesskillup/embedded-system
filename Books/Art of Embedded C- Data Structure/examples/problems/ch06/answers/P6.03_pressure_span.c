/* P6.03 — sample answer. Try the problem first! */
#include "../P6.03_pressure_span/problem.h"

#include <string.h>

uint16_t span_next(span_t *s, uint16_t kpa)
{
    uint16_t span = 1u;
    while (s->n > 0u && s->val[s->n - 1u] <= kpa) {   /* not higher: this reading covers it */
        s->n--;
        span = (uint16_t)(span + s->span[s->n]);
    }
    if (s->n == 64u) {                                  /* full: drop the oldest entry */
        memmove(&s->val[0], &s->val[1], 63u * sizeof s->val[0]);
        memmove(&s->span[0], &s->span[1], 63u * sizeof s->span[0]);
        s->n = 63u;
    }
    s->val[s->n] = kpa;
    s->span[s->n] = span;
    s->n++;
    return span;
}
