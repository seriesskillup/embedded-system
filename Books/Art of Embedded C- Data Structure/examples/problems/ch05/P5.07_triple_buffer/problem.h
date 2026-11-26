/* P5.07 — Three buffers for a slow consumer (§5.5) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct { volatile uint8_t full_mask; volatile uint32_t overruns; uint8_t next; } tb_t;   /* start: all zero */
void tb_dma_done(tb_t *t, uint8_t i);              /* interrupt: buffer i is full */
bool tb_take(tb_t *t, uint8_t *i);                 /* main loop: the oldest full buffer */
void tb_release(tb_t *t, uint8_t i);               /* main loop: done with buffer i */
#endif
