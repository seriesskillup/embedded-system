/* P11.04 — The first minute below a level (§11.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define SEG_N 64u
typedef struct { uint16_t t[2u * SEG_N]; } segmin_t;      /* as in §11.3: t[1] the minimum of all; leaves t[SEG_N ..] */
void     seg_build(segmin_t *s, const uint16_t *x);           /* given (in test.c) */
uint16_t first_below(const segmin_t *s, uint16_t l, uint16_t x);

#endif
