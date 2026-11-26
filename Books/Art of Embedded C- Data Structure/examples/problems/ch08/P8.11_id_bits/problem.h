/* P8.11 — How many bits for a random ID? (§8.5) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

unsigned id_bits(uint32_t n, double p);   /* 1 <= n <= 100000, 0 < p < 1 */

#endif
