/* P5.02 — A ring buffer of any size. Write your solution here (see README.md). */
#include "problem.h"

bool cq_put(cq_t *q, int16_t v)  { (void)q; (void)v; return false; }   /* your code */
bool cq_get(cq_t *q, int16_t *v) { (void)q; (void)v; return false; }
uint8_t cq_count(const cq_t *q)  { (void)q; return 0u; }
