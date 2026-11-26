/* P5.02 — A ring buffer of any size (§5.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { int16_t buf[10]; uint8_t head, tail, count; } cq_t;   /* start with all 0 */
bool    cq_put(cq_t *q, int16_t v);
bool    cq_get(cq_t *q, int16_t *v);
uint8_t cq_count(const cq_t *q);

#endif
