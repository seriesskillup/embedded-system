/* Chapter 3 — the weak versions from the Design choice boxes. For tests and labs only. */
#include "contrast.h"

/* WEAK: erase each bad sample by shifting the rest left: O(n^2) moves */
size_t keep_in_range_shift(int16_t *a, size_t n, int16_t lo, int16_t hi, uint32_t *moves)
{
    size_t i = 0;
    uint32_t m = 0;
    while (i < n) {
        if (a[i] >= lo && a[i] <= hi) { i++; continue; }
        for (size_t j = i; j + 1u < n; j++) { a[j] = a[j + 1u]; m++; }
        n--;                                   /* do not advance i: a new value is at a[i] */
    }
    if (moves) *moves += m;
    return n;
}

/* WEAK: sum the range each time: O(r - l) per query */
uint32_t range_sum_naive(const uint16_t *x, size_t l, size_t r)
{
    uint32_t s = 0;
    for (size_t i = l; i < r; i++) s += x[i];
    return s;
}

/* WEAK: capacity check forgets the terminator: writes cap + 1 bytes when n == cap */
size_t u32_to_dec_offby1(char *buf, size_t cap, uint32_t v)
{
    char tmp[10];
    size_t n = 0;
    do { tmp[n++] = (char)('0' + v % 10u); v /= 10u; } while (v != 0u);
    if (n > cap) return 0u;                    /* BUG: should be n + 1 > cap */
    for (size_t i = 0; i < n; i++) buf[i] = tmp[n - 1u - i];
    buf[n] = '\0';                             /* buf[cap] when n == cap      */
    return n;
}

/* WEAK: lower bound with lo = mid: never ends when hi == lo + 1 and a[lo] < key.
 * The step limit exists only so the test can report the endless loop. */
size_t lower_bound_stuck(const uint16_t *a, size_t n, uint16_t key, uint32_t limit, bool *stuck)
{
    size_t lo = 0, hi = n;
    uint32_t steps = 0;
    *stuck = false;
    while (lo < hi) {
        if (++steps > limit) { *stuck = true; break; }
        size_t mid = lo + (hi - lo) / 2u;
        if (a[mid] < key) lo = mid;            /* BUG: must be mid + 1 */
        else              hi = mid;
    }
    return lo;
}

static size_t seg(uint16_t v)
{
    size_t i = 1;
    while (ntc_adc[i] < v) i++;             /* ntc_adc[i-1] < v <= ntc_adc[i] */
    return i;
}

/* WEAK: divide first: (t1 - t0) / den is 0 for every segment of this table */
int16_t ntc_divide_first(uint16_t v)
{
    if (v <= ntc_adc[0]) return ntc_dC[0];
    if (v >= ntc_adc[NTC_N - 1]) return ntc_dC[NTC_N - 1];
    size_t i = seg(v);
    int32_t a0 = ntc_adc[i - 1u], den = ntc_adc[i] - a0;
    int32_t t0 = ntc_dC[i - 1u],  t1 = ntc_dC[i];
    return (int16_t)(t0 + (t1 - t0) / den * ((int32_t)v - a0));
}

/* BETTER, not best: multiply first, but no rounding: always rounds down */
int16_t ntc_no_round(uint16_t v)
{
    if (v <= ntc_adc[0]) return ntc_dC[0];
    if (v >= ntc_adc[NTC_N - 1]) return ntc_dC[NTC_N - 1];
    size_t i = seg(v);
    int32_t a0 = ntc_adc[i - 1u], den = ntc_adc[i] - a0;
    int32_t t0 = ntc_dC[i - 1u],  t1 = ntc_dC[i];
    return (int16_t)(t0 + (t1 - t0) * ((int32_t)v - a0) / den);
}
