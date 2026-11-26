/* P10.01 — A valid node tree (§10.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define NONE 0xFFu
typedef struct { uint32_t id; uint8_t left, right; } bnode_t;    /* a pool of nodes; links are indices, NONE = no child */

bool is_bst(const bnode_t *pool, uint8_t root);

#endif
