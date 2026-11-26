/* P10.02 — The nodes in an ID range (§10.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define NONE 0xFFu
typedef struct { uint32_t id; uint8_t left, right; } bnode_t;    /* a pool of nodes; links are indices, NONE = no child */

size_t ids_in_range(const bnode_t *pool, uint8_t root, uint32_t a, uint32_t b, uint32_t *out, size_t cap, uint32_t *visited);

#endif
