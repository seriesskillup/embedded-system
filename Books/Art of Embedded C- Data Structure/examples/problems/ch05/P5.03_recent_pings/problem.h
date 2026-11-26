/* P5.03 — Packets in the last 3 000 ms (§5.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint32_t t[32]; uint32_t wr, rd; } ping_q_t;   /* start with wr = rd (any value) */
uint32_t recent_ping(ping_q_t *q, uint32_t t_ms);

#endif
