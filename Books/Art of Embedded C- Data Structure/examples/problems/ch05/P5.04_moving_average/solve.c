/* P5.04 — A moving average of any power of 2. Write your solution here (see README.md). */
#include "problem.h"

void ma_init(ma_t *m, uint8_t k) { m->k = k; m->sum = 0; m->pos = 0; }   /* your code */
q15_t ma_step(ma_t *m, q15_t in) { (void)m; return in; }
