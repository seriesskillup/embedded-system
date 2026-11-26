/* Chapter 12 — graphs in a small memory: the gateway's mesh.
 *   §12.1.3  a walk with a fixed queue: hops from the gateway (breadth first)
 *   §12.2    the mesh as a bit matrix: one 32-bit row per node, links only when both ends report them
 *   §12.3    union-find: the groups of the mesh, joined link by link
 *   §12.4    a spanning tree for a broadcast: the tree of fewest hops, and the tree of least cost (Kruskal)
 * Vertices 0..15 are the node numbers of the node table (Chapter 8); vertex 16 is the gateway.
 * No malloc, no recursion. Host-test and target. */
#ifndef GRAPHS_H
#define GRAPHS_H
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define MESH_N   17u                    /* 16 nodes + the gateway */
#define GW       16u                    /* the gateway's vertex */
#define M_NONE   0xFFu                  /* no vertex, no hop count */
#define BIT(i)   ((uint32_t)1u << (i))
#define ALL_V    (BIT(MESH_N) - 1u)

uint8_t low_index(uint32_t x);          /* the index of the lowest set bit, x != 0 (Chapter 2, §2.1.3) */
uint8_t pop32(uint32_t x);              /* the number of set bits */

/* §12.2 — the mesh: what each vertex reports, and the links that both ends confirm.
 * A report: the set of vertices it hears, and the quality of each: good (cost 1), fair (2) or poor (4). */
typedef struct {
    uint32_t heard[MESH_N];             /* bit j of heard[i]: i reports that it hears j */
    uint32_t fair[MESH_N], poor[MESH_N];/* bit j: i rates the link to j fair / poor (else good) */
    uint32_t link[MESH_N];              /* bit j of link[i]: a link in both directions (mesh_links) */
} mesh_t;
void    mesh_init(mesh_t *m);
void    mesh_report(mesh_t *m, uint8_t v, uint32_t heard, uint32_t fair, uint32_t poor);   /* replaces v's report */
uint8_t mesh_links(mesh_t *m);          /* link[] from heard[]: returns the one-way reports (heard, not confirmed) */
uint8_t mesh_cost(const mesh_t *m, uint8_t a, uint8_t b);   /* 1, 2 or 4: the worse of the two ratings; 0: no link */

/* §12.1.3 — breadth first from src over link[]: hops and the parent toward src; returns the set reached */
uint32_t mesh_bfs(const mesh_t *m, uint8_t src, uint8_t hops[MESH_N], uint8_t parent[MESH_N]);

/* §12.3 — union-find: union by size, find with path halving */
typedef struct { uint8_t parent[MESH_N], size[MESH_N]; uint8_t groups; } uf_t;
void    uf_init(uf_t *u, uint8_t n);
uint8_t uf_find(uf_t *u, uint8_t x);
bool    uf_union(uf_t *u, uint8_t a, uint8_t b);    /* false: already in one group */
uint8_t mesh_groups(const mesh_t *m, uf_t *u);      /* union of every link; returns the number of groups */

/* §12.4 — the broadcast tree of least cost: Kruskal on the links, rooted at the gateway */
typedef struct { uint8_t a, b, cost; } medge_t;
#define MESH_EMAX (MESH_N * (MESH_N - 1u) / 2u)     /* 136 */
uint16_t mesh_mst(const mesh_t *m, medge_t *scratch, uint8_t parent[MESH_N]);   /* the total cost; parent[GW] = M_NONE;
                                                                                   unreached vertices get M_NONE */
uint8_t  tree_senders(const uint8_t parent[MESH_N], uint32_t reached);          /* vertices with a child: they forward */

#ifdef __cplusplus
}
#endif
#endif
