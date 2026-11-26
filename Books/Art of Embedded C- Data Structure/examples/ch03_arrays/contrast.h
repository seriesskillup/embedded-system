/* Chapter 3 — the weak versions of the Design choice boxes (contrast.c). */
#ifndef CH03_CONTRAST_H
#define CH03_CONTRAST_H
#include "arrays.h"

#ifdef __cplusplus
extern "C" {
#endif
size_t   keep_in_range_shift(int16_t *a, size_t n, int16_t lo, int16_t hi, uint32_t *moves);
uint32_t range_sum_naive(const uint16_t *x, size_t l, size_t r);
size_t   u32_to_dec_offby1(char *buf, size_t cap, uint32_t v);
size_t   lower_bound_stuck(const uint16_t *a, size_t n, uint16_t key, uint32_t limit, bool *stuck);
int16_t  ntc_divide_first(uint16_t v);
int16_t  ntc_no_round(uint16_t v);

#ifdef __cplusplus
}
#endif
#endif
