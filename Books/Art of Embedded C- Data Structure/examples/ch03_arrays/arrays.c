/* Chapter 3 — implementations (see arrays.h). */
#include "arrays.h"

size_t keep_in_range(int16_t *a, size_t n, int16_t lo, int16_t hi)
{
    size_t k = 0;                                /* invariant: a[0..k) = kept samples, in order */
    for (size_t i = 0; i < n; i++)
        if (a[i] >= lo && a[i] <= hi) a[k++] = a[i];
    return k;
}

void prefix_build(const uint16_t *x, size_t n, uint32_t *pre)
{
    pre[0] = 0u;
    for (size_t i = 0; i < n; i++) pre[i + 1] = pre[i] + x[i];
}

size_t u32_to_dec(char *buf, size_t cap, uint32_t v)
{
    char tmp[10];                                /* 4 294 967 295 has 10 digits */
    size_t n = 0;
    do { tmp[n++] = (char)('0' + v % 10u); v /= 10u; } while (v != 0u);
    if (n + 1u > cap) return 0u;                 /* no room for digits + '\0' */
    for (size_t i = 0; i < n; i++) buf[i] = tmp[n - 1u - i];   /* reverse */
    buf[n] = '\0';
    return n;
}

size_t linear_first_ge(const uint16_t *a, size_t n, uint16_t key, uint32_t *cmp)
{
    size_t i = 0;
    uint32_t count = 0;
    while (i < n) { count++; if (a[i] >= key) break; i++; }
    if (cmp) *cmp += count;
    return i;                                    /* n when no element is >= key */
}

size_t lower_bound_u16(const uint16_t *a, size_t n, uint16_t key, uint32_t *cmp)
{
    size_t lo = 0, hi = n;                       /* invariant: answer is in [lo, hi] */
    uint32_t count = 0;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2u;
        count++;
        if (a[mid] < key) lo = mid + 1u;         /* answer is right of mid */
        else              hi = mid;              /* mid may be the answer  */
    }
    if (cmp) *cmp += count;
    return lo;
}

int16_t ntc_to_dC(uint16_t v, ntc_status *st)
{
    if (v <= ntc_adc[0])         { *st = NTC_BELOW; return ntc_dC[0]; }
    if (v >= ntc_adc[NTC_N - 1]) { *st = NTC_ABOVE; return ntc_dC[NTC_N - 1]; }
    size_t i = lower_bound_u16(ntc_adc, NTC_N, v, 0);   /* ntc_adc[i-1] < v <= ntc_adc[i] */
    int32_t a0 = ntc_adc[i - 1u], a1 = ntc_adc[i];
    int32_t t0 = ntc_dC[i - 1u],  t1 = ntc_dC[i];
    int32_t num = (t1 - t0) * ((int32_t)v - a0);         /* at most 50 * 226 = 11 300: fits in int32_t */
    int32_t den = a1 - a0;
    *st = NTC_OK;
    return (int16_t)(t0 + (num + den / 2) / den);           /* round to nearest (num >= 0) */
}
