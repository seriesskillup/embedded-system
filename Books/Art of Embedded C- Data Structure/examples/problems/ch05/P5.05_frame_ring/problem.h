/* P5.05 — Whole packets through a byte ring (§5.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define FR_N 64u
typedef struct { uint8_t buf[FR_N]; volatile uint32_t wr, rd; } frame_ring_t;   /* start with wr = rd (any value) */
bool   fr_put(frame_ring_t *r, const uint8_t *p, uint8_t n);       /* producer: all or nothing */
size_t fr_get(frame_ring_t *r, uint8_t *out, size_t cap);          /* consumer: the length, or 0 */

#endif
