/* P4.05 — A consistent copy with a sequence counter. Write your solution here (see README.md). */
#include "problem.h"

uint32_t snap_read(const snap_t *r, reading_t *out)
{
    out->seq = rd(&r->seq);                                   /* your code: one packet only */
    out->moisture = rd(&r->moisture);
    out->battery_mv = rd(&r->battery_mv);
    return 0;
}
