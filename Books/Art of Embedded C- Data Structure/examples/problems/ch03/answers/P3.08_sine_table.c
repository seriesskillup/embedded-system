/* P3.08 — sample answer. Try the problem first! */
#include "../P3.08_sine_table/problem.h"

int16_t sin_ddeg(int32_t a)
{
    int32_t x = a % 3600;                         /* -3599 .. 3599 */
    if (x < 0) x += 3600;                         /* 0 .. 3599 */
    int neg = 0;
    if (x >= 1800) { x -= 1800; neg = 1; }        /* quarters 2 and 3: sign flipped */
    if (x > 900)   x = 1800 - x;                  /* quarter 1: mirror of quarter 0 */
    int32_t i = x / 10, f = x % 10;               /* whole degrees, tenths */
    int32_t s0 = sin_q15_deg[i];
    int32_t s1 = (i < 90) ? sin_q15_deg[i + 1] : s0;
    int32_t s = s0 + ((s1 - s0) * f + 5) / 10;    /* s1 >= s0: rounds to nearest */
    return (int16_t)(neg ? -s : s);
}
