/* P1.06 — A calibration table in half the flash (§1.5) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool     delta_pack(const uint16_t *in, size_t n, uint16_t *base, int8_t *delta);
uint16_t delta_get(const uint16_t *base, const int8_t *delta, size_t i);

#endif
