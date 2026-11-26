/* P5.04 — A moving average of any power of 2 (§5.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef int16_t q15_t;
typedef struct { q15_t x[64]; int32_t sum; uint8_t pos, k; } ma_t;
void  ma_init(ma_t *m, uint8_t k);
q15_t ma_step(ma_t *m, q15_t in);
#endif
