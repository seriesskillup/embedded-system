/* P5.07 — Three buffers for a slow consumer. Write your solution here (see README.md). */
#include "problem.h"

void tb_dma_done(tb_t *t, uint8_t i) { (void)t; (void)i; }   /* your code */
bool tb_take(tb_t *t, uint8_t *i) { (void)t; *i = 0; return false; }
void tb_release(tb_t *t, uint8_t i) { (void)t; (void)i; }
