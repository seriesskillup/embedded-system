/* P10.04 — The k-th smallest ID (§10.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define NONE 0xFFu
typedef struct { uint32_t id; uint8_t left, right; } bnode_t;    /* a pool of nodes; links are indices, NONE = no child */

bool kth_smallest(const bnode_t *pool, uint8_t root, size_t k, uint32_t *out);

#endif
