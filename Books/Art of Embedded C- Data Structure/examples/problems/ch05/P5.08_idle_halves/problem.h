/* P5.08 — A half that ends early: the idle line (§5.5) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct { uint16_t half; uint16_t len[2]; volatile uint8_t ready_mask; volatile uint32_t overruns; uint8_t next; } idle_pp_t;
void     ipp_init(idle_pp_t *p, uint16_t half);
void     ipp_done(idle_pp_t *p, uint8_t h, uint16_t n);   /* interrupt: half h ends with n bytes */
uint16_t ipp_take(idle_pp_t *p, uint8_t *h);              /* main loop: the length of the next ready half, or 0 */
void     ipp_release(idle_pp_t *p, uint8_t h);

#endif
