/* P10.03 — The depth without recursion (§10.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define NONE 0xFFu
typedef struct { uint32_t id; uint8_t left, right; } bnode_t;    /* a pool of nodes; links are indices, NONE = no child */

uint8_t tree_depth(const bnode_t *pool, uint8_t root, uint8_t *widest);

#endif
