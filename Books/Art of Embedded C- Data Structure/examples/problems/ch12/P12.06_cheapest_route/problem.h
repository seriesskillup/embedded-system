/* P12.06 — The cheapest route to the gateway (§12.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
void routes(const uint8_t cost[17][17], uint8_t n, uint8_t src, uint16_t *dist, uint8_t *prev);

#endif
