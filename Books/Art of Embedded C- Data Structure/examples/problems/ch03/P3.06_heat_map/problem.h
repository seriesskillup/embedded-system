/* P3.06 — Dry patches on an 8 × 8 grid of plots (§3.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdint.h>

void     heat_build(const uint16_t px[8][8], uint32_t pre[9][9]);
uint32_t heat_sum(const uint32_t pre[9][9], int r0, int c0, int r1, int c1);

#endif
