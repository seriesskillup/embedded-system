/* Chapter 3 labs — YOUR TURN.
 * This is the only file you change for the lab tasks. Each function starts as a simple version,
 * so the sketch builds and runs as it is. The menu measures your version next to the others.
 * Sample answers, with the reason for each result: the Lab Manual of Chapter 3
 * (Rev-0/Lab-Manual/ch-3_lab-manual.md).
 * No board yet? pc/check_your_turn.c checks on the PC that your functions give the right results.
 */
#include "your_turn.h"
#include "arrays.h"
#include "ntc_pow2_table.h"

/* ---- Lab 3.1, your turn: drop repeated readings in place (keep a value when it differs
 *      from the last KEPT value); return the new length ---- */
size_t drop_repeats_mine(int16_t *a, size_t n)
{
    (void)a;
    return n;                                     /* keeps everything: replace this */
}

/* ---- Lab 3.2, your turn: half the RAM with 16-bit totals (ranges of at most 16 samples) ---- */
void prefix16_build_mine(const uint16_t *x, size_t n, uint16_t *pre)
{
    pre[0] = 0u;
    for (size_t i = 0; i < n; i++) pre[i + 1u] = (uint16_t)(pre[i] + x[i]);   /* wraps at 2^16 */
}

uint16_t range16_avg_mine(const uint16_t *pre, size_t l, size_t r)          /* average of x[l..r) */
{
    return (uint16_t)((pre[r] - pre[l]) / (r - l));   /* naive: wrong when the totals wrap */
}

/* ---- the Lab Manual, your turn: no search and no division, with ntc_pow2_dC[] (one entry every
 *      64 ADC values, ntc_pow2_table.h): segment = v >> 6, position = v & 63 ---- */
int16_t ntc_mine(uint16_t v)
{
    ntc_status st;
    (void)ntc_pow2_dC;
    return ntc_to_dC(v, &st);                  /* replace with your version */
}
