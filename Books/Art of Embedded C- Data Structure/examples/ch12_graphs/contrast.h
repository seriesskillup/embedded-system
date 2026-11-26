/* Chapter 12 — the other designs of the "three possible solutions" and design-choice tables, and the sample field.
 * Host-test and target. */
#ifndef CONTRAST_H
#define CONTRAST_H
#include "graphs.h"
#include "hashcrc.h"
#ifdef __cplusplus
extern "C" {
#endif
/* the sample field of the book: 16 nodes on a 4 x 4 grid, 30 m apart, the gateway beside node 0 (Figure 12.2) */
void field_mesh(mesh_t *m);
void field_cut(mesh_t *m);              /* a barrier between columns 1 and 2: no report crosses it (§12.3) */
uint8_t uf_max_depth(const uint8_t parent[MESH_N]);   /* the longest climb to a root */

/* §12.2 a byte matrix: adj[i][j] = the cost of the link, 0 = none (289 bytes) */
typedef struct { uint8_t adj[MESH_N][MESH_N]; } mesh8_t;
void     mesh8_from(mesh8_t *b, const mesh_t *m);
uint8_t  mesh8_degree(const mesh8_t *b, uint8_t v, uint32_t *ops);
uint8_t  mesh8_common(const mesh8_t *b, uint8_t a, uint8_t c, uint32_t *ops);   /* neighbours of both */
/* §12.2 compressed rows (CSR): the neighbours of v are dst[start[v] .. start[v + 1] - 1] */
typedef struct { uint8_t start[MESH_N + 1u]; uint8_t dst[2u * MESH_EMAX]; uint8_t cost[2u * MESH_EMAX]; uint16_t m; } meshcsr_t;
void     csr_from(meshcsr_t *c, const mesh_t *m);
uint8_t  csr_common(const meshcsr_t *c, uint8_t a, uint8_t b, uint32_t *ops);  /* merge of two sorted rows */

/* §12.2.1 a walk over 32-bit node IDs: the set of IDs already visited, as a list or as the hash set of Chapter 8 */
typedef struct { uint32_t a, b; } idlink_t;
uint8_t walk_ids_list(const idlink_t *l, uint8_t nl, uint32_t start, uint32_t *ops);
uint8_t walk_ids_hash(const idlink_t *l, uint8_t nl, uint32_t start, uint32_t *ops);

/* §12.3 groups by a walk from every vertex not yet labelled; and union-find with no balance and no halving */
uint8_t groups_by_walk(const mesh_t *m, uint8_t label[MESH_N]);
typedef struct { uint8_t parent[MESH_N]; } ufn_t;
void    ufn_init(ufn_t *u);
uint8_t ufn_find(const ufn_t *u, uint8_t x, uint32_t *steps);
bool    ufn_union(ufn_t *u, uint8_t a, uint8_t b, uint32_t *steps);  /* a's root below b's root */

/* §12.4 the broadcast by flooding: every vertex that gets the message sends it once */
void    flood(const mesh_t *m, uint8_t *senders, uint16_t *receptions);
uint16_t tree_cost(const mesh_t *m, const uint8_t parent[MESH_N]);    /* the sum of the costs of the tree's links */
#ifdef __cplusplus
}
#endif
#endif
