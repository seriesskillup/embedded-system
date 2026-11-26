/* P3.07 — Find a calibration point (§3.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stddef.h>
#include <stdint.h>

int32_t find_u16(const uint16_t *a, size_t n, uint16_t key);

#endif
