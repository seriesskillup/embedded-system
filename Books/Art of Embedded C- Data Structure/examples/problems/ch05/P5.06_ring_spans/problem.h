/* P5.06 — The waiting bytes in at most two pieces (§5.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define SP_N 16u
typedef struct { uint8_t buf[SP_N]; volatile uint32_t wr, rd; } span_ring_t;
typedef struct { const uint8_t *ptr[2]; uint32_t len[2]; } spans_t;
uint32_t rb_spans(const span_ring_t *r, spans_t *s);
void     rb_consume(span_ring_t *r, uint32_t n);

#endif
