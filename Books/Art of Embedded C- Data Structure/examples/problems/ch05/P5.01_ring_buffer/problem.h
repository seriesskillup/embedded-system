/* P5.01 — A byte ring buffer for a UART (§5.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stdint.h>

#define RB_N 16u
typedef struct { uint8_t buf[RB_N]; uint32_t wr, rd; } rb_t;
bool rb_put(rb_t *r, uint8_t b);
bool rb_get(rb_t *r, uint8_t *b);
uint32_t rb_count(const rb_t *r);

#endif
