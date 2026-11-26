/* P4.02 — Replay a race on the packet counter (§4.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef enum { CTX_MAIN = 0, CTX_ISR = 1 } ctx_t;
typedef enum { OP_LOAD, OP_ADD, OP_STORE } op_t;
typedef struct { ctx_t ctx; op_t op; } step_t;
uint32_t replay(uint32_t start, const step_t *steps, int n, uint32_t *lost);

#endif
