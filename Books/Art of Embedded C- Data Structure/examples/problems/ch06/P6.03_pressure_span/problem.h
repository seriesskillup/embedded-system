/* P6.03 — The span of each moisture reading (§6.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint16_t val[64]; uint16_t span[64]; uint8_t n; } span_t;   /* start with n = 0 */
uint16_t span_next(span_t *s, uint16_t kpa);

#endif
