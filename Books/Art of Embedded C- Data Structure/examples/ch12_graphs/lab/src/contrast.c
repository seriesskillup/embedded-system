/* Chapter 12 — the other designs (see contrast.h). */
#include <string.h>
#include "contrast.h"

void field_mesh(mesh_t *m)
{
    /* node k at column k % 4, row k / 4. A link to the four nearest (30 m) is good, to a diagonal (42 m) fair,
     * two steps along a row or a column (60 m) poor. The gateway stands beside node 0: good to 0, fair to 4, poor to 1.
     * Node 15 hears node 10 but 10 does not hear 15: a one-way report. */
    uint32_t heard[MESH_N] = { 0 }, fair[MESH_N] = { 0 }, poor[MESH_N] = { 0 };
    for (int a = 0; a < 16; a++)
        for (int b = 0; b < 16; b++) {
            if (a == b) continue;
            int dx = a % 4 - b % 4, dy = a / 4 - b / 4; if (dx < 0) dx = -dx; if (dy < 0) dy = -dy;
            if (dx + dy == 1) heard[a] |= BIT(b);
            else if (dx == 1 && dy == 1) { heard[a] |= BIT(b); fair[a] |= BIT(b); }
            else if ((dx == 2 && dy == 0) || (dx == 0 && dy == 2)) { heard[a] |= BIT(b); poor[a] |= BIT(b); }
        }
    heard[GW] = BIT(0) | BIT(4) | BIT(1); fair[GW] = BIT(4); poor[GW] = BIT(1);
    heard[0] |= BIT(GW); heard[4] |= BIT(GW); fair[4] |= BIT(GW); heard[1] |= BIT(GW); poor[1] |= BIT(GW);
    heard[10] &= ~BIT(15); heard[15] |= BIT(10); fair[15] |= BIT(10);   /* 10 and 15 are diagonal: one way only */
    mesh_init(m);
    for (uint8_t v = 0; v < MESH_N; v++) mesh_report(m, v, heard[v], fair[v], poor[v]);
    (void)mesh_links(m);
}

void field_cut(mesh_t *m)
{
    for (uint8_t v = 0; v < 16u; v++) {
        uint32_t other = 0;
        for (uint8_t j = 0; j < 16u; j++) if ((v % 4u < 2u) != (j % 4u < 2u)) other |= BIT(j);
        mesh_report(m, v, m->heard[v] & ~other, m->fair[v], m->poor[v]);
    }
    (void)mesh_links(m);
}

uint8_t uf_max_depth(const uint8_t parent[MESH_N])
{
    uint8_t best = 0;
    for (uint8_t v = 0; v < MESH_N; v++) { uint8_t d = 0, x = v; while (parent[x] != x) { x = parent[x]; d++; } if (d > best) best = d; }
    return best;
}

void mesh8_from(mesh8_t *b, const mesh_t *m)
{
    for (uint8_t i = 0; i < MESH_N; i++) for (uint8_t j = 0; j < MESH_N; j++) b->adj[i][j] = mesh_cost(m, i, j);
}
uint8_t mesh8_degree(const mesh8_t *b, uint8_t v, uint32_t *ops)
{
    uint8_t d = 0;
    for (uint8_t j = 0; j < MESH_N; j++) { (*ops)++; if (b->adj[v][j]) d++; }
    return d;
}
uint8_t mesh8_common(const mesh8_t *b, uint8_t a, uint8_t c, uint32_t *ops)
{
    uint8_t n = 0;
    for (uint8_t j = 0; j < MESH_N; j++) { (*ops)++; if (b->adj[a][j] && b->adj[c][j]) n++; }
    return n;
}

void csr_from(meshcsr_t *c, const mesh_t *m)
{
    uint16_t k = 0;
    for (uint8_t i = 0; i < MESH_N; i++) {
        c->start[i] = (uint8_t)k;
        for (uint8_t j = 0; j < MESH_N; j++) if (m->link[i] & BIT(j)) { c->dst[k] = j; c->cost[k] = mesh_cost(m, i, j); k++; }
    }
    c->start[MESH_N] = (uint8_t)k; c->m = k;
}
uint8_t csr_common(const meshcsr_t *c, uint8_t a, uint8_t b, uint32_t *ops)
{
    uint8_t i = c->start[a], j = c->start[b], n = 0;
    while (i < c->start[a + 1u] && j < c->start[b + 1u]) {      /* both rows are sorted: one merge */
        (*ops)++;
        if (c->dst[i] == c->dst[j]) { n++; i++; j++; } else if (c->dst[i] < c->dst[j]) i++; else j++;
    }
    return n;
}

/* the walks over IDs: a queue of IDs; "seen" is a list or a hash set */
static bool list_has(const uint32_t *s, uint8_t n, uint32_t id, uint32_t *ops)
{
    for (uint8_t i = 0; i < n; i++) { (*ops)++; if (s[i] == id) return true; }
    return false;
}
uint8_t walk_ids_list(const idlink_t *l, uint8_t nl, uint32_t start, uint32_t *ops)
{
    uint32_t seen[MESH_N], q[MESH_N]; uint8_t ns = 0, head = 0, tail = 0;
    seen[ns++] = start; q[tail++] = start;
    while (head < tail) {
        uint32_t v = q[head++];
        for (uint8_t k = 0; k < nl; k++) {
            uint32_t w = l[k].a == v ? l[k].b : l[k].b == v ? l[k].a : 0u;
            if (w == 0u || list_has(seen, ns, w, ops) || ns == MESH_N) continue;
            seen[ns++] = w; q[tail++] = w;
        }
    }
    return ns;
}
uint8_t walk_ids_hash(const idlink_t *l, uint8_t nl, uint32_t start, uint32_t *ops)
{
    ht_t seen; ht_init(&seen);
    uint32_t q[MESH_N]; uint8_t head = 0, tail = 0, probes;
    (void)ht_insert(&seen, start, 0u); q[tail++] = start;
    while (head < tail) {
        uint32_t v = q[head++];
        for (uint8_t k = 0; k < nl; k++) {
            uint32_t w = l[k].a == v ? l[k].b : l[k].b == v ? l[k].a : 0u;
            if (w == 0u) continue;
            bool f = ht_find(&seen, w, NULL, &probes); *ops += probes;
            if (f || tail == MESH_N) continue;
            (void)ht_insert(&seen, w, tail); q[tail++] = w;
        }
    }
    return tail;
}

uint8_t groups_by_walk(const mesh_t *m, uint8_t label[MESH_N])
{
    uint8_t hops[MESH_N], par[MESH_N], g = 0; uint32_t done = 0;
    memset(label, M_NONE, MESH_N);
    for (uint8_t s = 0; s < MESH_N; s++) {
        if (done & BIT(s)) continue;
        uint32_t r = mesh_bfs(m, s, hops, par); done |= r;
        for (uint8_t v = 0; v < MESH_N; v++) if (r & BIT(v)) label[v] = g;
        g++;
    }
    return g;
}

void ufn_init(ufn_t *u) { for (uint8_t i = 0; i < MESH_N; i++) u->parent[i] = i; }
uint8_t ufn_find(const ufn_t *u, uint8_t x, uint32_t *steps)
{
    while (u->parent[x] != x) { x = u->parent[x]; (*steps)++; }
    return x;
}
bool ufn_union(ufn_t *u, uint8_t a, uint8_t b, uint32_t *steps)
{
    a = ufn_find(u, a, steps); b = ufn_find(u, b, steps);
    if (a == b) return false;
    u->parent[a] = b;
    return true;
}

void flood(const mesh_t *m, uint8_t *senders, uint16_t *receptions)
{
    uint8_t hops[MESH_N], par[MESH_N];
    uint32_t r = mesh_bfs(m, GW, hops, par);
    *senders = pop32(r);                             /* every vertex that has the message sends it once */
    uint16_t rx = 0;
    for (uint8_t v = 0; v < MESH_N; v++) if (r & BIT(v)) rx = (uint16_t)(rx + pop32(m->link[v]));
    *receptions = rx;                                /* each send is heard by every neighbour */
}

uint16_t tree_cost(const mesh_t *m, const uint8_t parent[MESH_N])
{
    uint16_t t = 0;
    for (uint8_t v = 0; v < MESH_N; v++) if (parent[v] != M_NONE) t = (uint16_t)(t + mesh_cost(m, v, parent[v]));
    return t;
}
