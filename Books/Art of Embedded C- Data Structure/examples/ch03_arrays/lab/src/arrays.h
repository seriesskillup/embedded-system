/* Chapter 3 — Arrays, Searching and Lookup Tables. Portable C17, no heap. */
#ifndef ARRAYS_H
#define ARRAYS_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* §3.2 in-place filter: keep samples in [lo, hi]; returns the new length. */
size_t keep_in_range(int16_t *a, size_t n, int16_t lo, int16_t hi);

/* §3.3 prefix sums over [0, n): pre has n + 1 entries, pre[0] = 0. */
void     prefix_build(const uint16_t *x, size_t n, uint32_t *pre);
static inline uint32_t range_sum(const uint32_t *pre, size_t l, size_t r) { return pre[r] - pre[l]; } /* x[l..r) */

/* Chapter 10, §10.1.3 bounded text: write v in decimal into buf (capacity cap, incl. '\0').
 * Returns the length written, or 0 if it does not fit. */
size_t u32_to_dec(char *buf, size_t cap, uint32_t v);

/* §3.1.3 searching a sorted array; *cmp counts comparisons if not NULL. */
size_t linear_first_ge(const uint16_t *a, size_t n, uint16_t key, uint32_t *cmp);
size_t lower_bound_u16(const uint16_t *a, size_t n, uint16_t key, uint32_t *cmp);

/* §3.4 NTC thermistor: ADC value -> temperature in 0.1 degC (table + interpolation). */
#define NTC_N 21
extern const uint16_t ntc_adc[NTC_N];   /* ascending ADC values   */
extern const int16_t  ntc_dC[NTC_N];    /* temperature, 0.1 degC */
typedef enum { NTC_OK = 0, NTC_BELOW = 1, NTC_ABOVE = 2 } ntc_status;
int16_t ntc_to_dC(uint16_t v, ntc_status *st);

#ifdef __cplusplus
}
#endif
#endif
