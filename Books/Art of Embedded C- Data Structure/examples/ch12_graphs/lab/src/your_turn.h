/* Chapter 12 labs — the "Your turn" functions (src/your_turn.c). */
#ifndef YOUR_TURN_H
#define YOUR_TURN_H
#include <stdbool.h>
#include <stdint.h>
#include "graphs.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Lab 12.1: the vertices that v hears, but that do not hear v (its one-way reports) */
uint32_t oneway_mine(const mesh_t *m, uint8_t v);
/* Lab 12.2: the set of the vertices in the group of v */
uint32_t group_of_mine(uf_t *u, uint8_t v);
/* Lab 12.3: the depth of a tree given by parent[] (the root has M_NONE): the longest climb to the root */
uint8_t tree_depth_mine(const uint8_t parent[MESH_N]);
#ifdef __cplusplus
}
#endif
#endif
