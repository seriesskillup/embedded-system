/* P11.01 — The nodes with moisture in a range (§11.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MR_NODES 16u
#define MR_BINS  64u
typedef struct { uint32_t t[MR_BINS + 1u]; uint8_t bin[MR_NODES]; } mr_t;    /* bin[n] = 0xFF: node n not counted */

void     mr_init(mr_t *m);
void     mr_set(mr_t *m, uint8_t node, uint8_t bin);
void     mr_forget(mr_t *m, uint8_t node);
uint32_t mr_count(const mr_t *m, uint8_t a, uint8_t b);      /* nodes with a bin in [a, b) */

#endif
