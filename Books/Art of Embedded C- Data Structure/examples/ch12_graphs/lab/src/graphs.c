/* Chapter 12 — graphs in a small memory (see graphs.h). */
#include <string.h>
#include "graphs.h"

static const uint8_t debruijn[32] = { 0, 1, 28, 2, 29, 14, 24, 3, 30, 22, 20, 15, 25, 17, 4, 8,
                                      31, 27, 13, 23, 21, 19, 16, 7, 26, 12, 18, 6, 11, 5, 10, 9 };
uint8_t low_index(uint32_t x) { return debruijn[((x & (0u - x)) * 0x077CB531u) >> 27]; }
uint8_t pop32(uint32_t x)
{
    x = x - ((x >> 1) & 0x55555555u);
    x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);
    return (uint8_t)((((x + (x >> 4)) & 0x0F0F0F0Fu) * 0x01010101u) >> 24);
}

/* ---- §12.2 the mesh as a bit matrix ---- */
void mesh_init(mesh_t *m) { memset(m, 0, sizeof *m); }

void mesh_report(mesh_t *m, uint8_t v, uint32_t heard, uint32_t fair, uint32_t poor)
{
    if (v >= MESH_N) return;
    heard &= ALL_V & ~BIT(v);                        /* no self-links, no vertex above 16 */
    m->heard[v] = heard; m->fair[v] = fair & heard; m->poor[v] = poor & heard;
}

uint8_t mesh_links(mesh_t *m)
{
    uint8_t oneway = 0;
    for (uint8_t i = 0; i < MESH_N; i++) {
        uint32_t confirmed = 0, h = m->heard[i];
        while (h != 0u) {                            /* each vertex j that i hears ... */
            uint8_t j = low_index(h); h &= h - 1u;
            if (m->heard[j] & BIT(i)) confirmed |= BIT(j);   /* ... and that hears i */
            else oneway++;
        }
        m->link[i] = confirmed;
    }
    return oneway;
}

static uint8_t rating(const mesh_t *m, uint8_t a, uint8_t b)
{
    return (m->poor[a] & BIT(b)) ? 4u : (m->fair[a] & BIT(b)) ? 2u : 1u;
}
uint8_t mesh_cost(const mesh_t *m, uint8_t a, uint8_t b)
{
    if (a >= MESH_N || b >= MESH_N || !(m->link[a] & BIT(b))) return 0u;
    uint8_t x = rating(m, a, b), y = rating(m, b, a);
    return x > y ? x : y;                            /* the worse end decides */
}

/* ---- §12.1.3 breadth first, with a queue of MESH_N entries: each vertex enters once ---- */
uint32_t mesh_bfs(const mesh_t *m, uint8_t src, uint8_t hops[MESH_N], uint8_t parent[MESH_N])
{
    uint8_t q[MESH_N], head = 0, tail = 0;
    uint32_t seen = BIT(src);
    memset(hops, M_NONE, MESH_N); memset(parent, M_NONE, MESH_N);
    hops[src] = 0; q[tail++] = src;
    while (head < tail) {
        uint8_t v = q[head++];
        uint32_t fresh = m->link[v] & ~seen;         /* every new neighbour in one AND */
        seen |= fresh;
        while (fresh != 0u) {
            uint8_t j = low_index(fresh); fresh &= fresh - 1u;
            hops[j] = (uint8_t)(hops[v] + 1u); parent[j] = v; q[tail++] = j;
        }
    }
    return seen;
}

/* ---- §12.3 union-find ---- */
void uf_init(uf_t *u, uint8_t n)
{
    for (uint8_t i = 0; i < n; i++) { u->parent[i] = i; u->size[i] = 1u; }
    u->groups = n;
}

uint8_t uf_find(uf_t *u, uint8_t x)
{
    while (u->parent[x] != x) {
        u->parent[x] = u->parent[u->parent[x]];      /* path halving: point to the grandparent */
        x = u->parent[x];
    }
    return x;
}

bool uf_union(uf_t *u, uint8_t a, uint8_t b)
{
    a = uf_find(u, a); b = uf_find(u, b);
    if (a == b) return false;
    if (u->size[a] < u->size[b]) { uint8_t t = a; a = b; b = t; }
    u->parent[b] = a;                                /* the smaller group hangs below the larger */
    u->size[a] = (uint8_t)(u->size[a] + u->size[b]);
    u->groups--;
    return true;
}

uint8_t mesh_groups(const mesh_t *m, uf_t *u)
{
    uf_init(u, MESH_N);
    for (uint8_t i = 0; i < MESH_N; i++) {
        uint32_t up = m->link[i] & ~(BIT(i + 1u) - 1u);   /* each link once: j > i */
        while (up != 0u) { uint8_t j = low_index(up); up &= up - 1u; (void)uf_union(u, i, j); }
    }
    return u->groups;
}

/* ---- §12.4 the tree of least cost ---- */
uint16_t mesh_mst(const mesh_t *m, medge_t *e, uint8_t parent[MESH_N])
{
    uint8_t n = 0;
    for (uint8_t i = 0; i < MESH_N; i++) {           /* the links, each once, sorted by cost (insertion sort) */
        uint32_t up = m->link[i] & ~(BIT(i + 1u) - 1u);
        while (up != 0u) {
            uint8_t j = low_index(up); up &= up - 1u;
            medge_t x = { i, j, mesh_cost(m, i, j) };
            uint8_t k = n++;
            while (k > 0u && e[k - 1u].cost > x.cost) { e[k] = e[k - 1u]; k--; }   /* stable: equal costs keep order */
            e[k] = x;
        }
    }
    uf_t u; uf_init(&u, MESH_N);
    uint32_t tree[MESH_N]; memset(tree, 0, sizeof tree);
    for (uint8_t k = 0; k < n; k++)                  /* the cheapest link that joins two groups */
        if (uf_union(&u, e[k].a, e[k].b)) { tree[e[k].a] |= BIT(e[k].b); tree[e[k].b] |= BIT(e[k].a); }
    /* root the tree at the gateway: a walk over the tree's links gives each vertex its parent */
    uint8_t q[MESH_N], head = 0, tail = 0; uint32_t seen = BIT(GW);
    memset(parent, M_NONE, MESH_N);
    q[tail++] = GW;
    while (head < tail) {
        uint8_t v = q[head++]; uint32_t fresh = tree[v] & ~seen; seen |= fresh;
        while (fresh != 0u) { uint8_t j = low_index(fresh); fresh &= fresh - 1u; parent[j] = v; q[tail++] = j; }
    }
    uint16_t total = 0;                              /* the cost of the gateway's tree; other groups are not reached */
    for (uint8_t v = 0; v < MESH_N; v++) if (parent[v] != M_NONE) total = (uint16_t)(total + mesh_cost(m, v, parent[v]));
    return total;
}

uint8_t tree_senders(const uint8_t parent[MESH_N], uint32_t reached)
{
    uint32_t has_child = 0;
    for (uint8_t v = 0; v < MESH_N; v++) if ((reached & BIT(v)) && parent[v] != M_NONE) has_child |= BIT(parent[v]);
    return pop32(has_child | (reached & BIT(GW)));  /* the gateway always sends the first copy */
}
