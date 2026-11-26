/* Chapter 12 — host-test of the mesh: every function against a slow reference, on 3 000 random meshes.
 * gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_graphs.c graphs.c -o t && ./t
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "graphs.h"

static uint32_t rs = 2026u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

static void random_mesh(mesh_t *m, uint32_t pct)
{
    uint32_t h[MESH_N] = { 0 }, f[MESH_N] = { 0 }, p[MESH_N] = { 0 };
    for (uint8_t i = 0; i < MESH_N; i++)
        for (uint8_t j = 0; j < MESH_N; j++) {
            if (i == j || rnd() % 100u >= pct) continue;
            h[i] |= BIT(j);
            uint32_t q = rnd() % 3u; if (q == 1u) f[i] |= BIT(j); if (q == 2u) p[i] |= BIT(j);
        }
    mesh_init(m);
    for (uint8_t v = 0; v < MESH_N; v++) mesh_report(m, v, h[v], f[v], p[v]);
}

int main(void)
{
    /* §12.2: links only both ways; one-way reports counted; the worse rating decides the cost */
    mesh_t m; mesh_init(&m);
    mesh_report(&m, 0, BIT(1) | BIT(2) | BIT(0), BIT(1), 0);   /* a self-link is ignored */
    mesh_report(&m, 1, BIT(0), 0, BIT(0));
    mesh_report(&m, 2, 0, 0, 0);
    assert(mesh_links(&m) == 1u && m.link[0] == BIT(1) && m.link[1] == BIT(0) && m.link[2] == 0u);
    assert(mesh_cost(&m, 0, 1) == 4u && mesh_cost(&m, 1, 0) == 4u && mesh_cost(&m, 0, 2) == 0u);
    for (uint32_t x = 1; x != 0u; x <<= 1) assert(low_index(x) < 32u && BIT(low_index(x)) == x);
    assert(pop32(0xFFFFFFFFu) == 32u && pop32(0x00010001u) == 2u);

    for (int t = 0; t < 3000; t++) {
        random_mesh(&m, 5u + (uint32_t)t % 40u);
        (void)mesh_links(&m);
        /* the reference: all-pairs hop counts by Floyd-Warshall */
        uint8_t d[MESH_N][MESH_N];
        for (uint8_t i = 0; i < MESH_N; i++) for (uint8_t j = 0; j < MESH_N; j++)
            d[i][j] = i == j ? 0u : (m.link[i] & BIT(j)) ? 1u : 200u;
        for (uint8_t k = 0; k < MESH_N; k++) for (uint8_t i = 0; i < MESH_N; i++) for (uint8_t j = 0; j < MESH_N; j++)
            if (d[i][k] + d[k][j] < d[i][j]) d[i][j] = (uint8_t)(d[i][k] + d[k][j]);
        for (uint8_t k = 0; k < MESH_N; k++) for (uint8_t j = 0; j < MESH_N; j++) assert(((m.link[k] >> j) & 1u) == ((m.link[j] >> k) & 1u));
        uint8_t hops[MESH_N], par[MESH_N];
        uint32_t r = mesh_bfs(&m, GW, hops, par);
        for (uint8_t v = 0; v < MESH_N; v++) {
            bool in = (r >> v) & 1u;
            assert(in == (d[GW][v] < 200u));
            if (in) { assert(hops[v] == d[GW][v]); if (v != GW) assert(hops[par[v]] + 1u == hops[v] && (m.link[v] & BIT(par[v]))); }
            else assert(hops[v] == M_NONE && par[v] == M_NONE);
        }
        /* §12.3: same group <=> a path */
        uf_t u; uint8_t g = mesh_groups(&m, &u), roots = 0;
        for (uint8_t i = 0; i < MESH_N; i++) {
            if (uf_find(&u, i) == i) roots++;
            for (uint8_t j = 0; j < MESH_N; j++) assert((uf_find(&u, i) == uf_find(&u, j)) == (d[i][j] < 200u));
        }
        assert(roots == g);
        /* §12.4: the tree spans the gateway's group; its cost equals Prim's minimum */
        medge_t e[MESH_EMAX]; uint8_t tp[MESH_N];
        uint16_t c = mesh_mst(&m, e, tp);
        uint32_t covered = BIT(GW); uint16_t prim = 0;
        for (;;) {                                      /* Prim from the gateway, the slow way */
            uint8_t best = 0, bv = M_NONE;
            for (uint8_t a = 0; a < MESH_N; a++) if (covered & BIT(a))
                for (uint8_t b = 0; b < MESH_N; b++) if (!(covered & BIT(b))) {
                    uint8_t x = mesh_cost(&m, a, b);
                    if (x && (bv == M_NONE || x < best)) { best = x; bv = b; }
                }
            if (bv == M_NONE) break;
            covered |= BIT(bv); prim = (uint16_t)(prim + best);
        }
        assert(c == prim && covered == r);
        for (uint8_t v = 0; v < MESH_N; v++) {
            if (v == GW || !(r & BIT(v))) { assert(tp[v] == M_NONE); continue; }
            uint8_t x = v, steps = 0;                   /* every vertex climbs to the gateway */
            while (x != GW && steps <= MESH_N) { assert(tp[x] != M_NONE && mesh_cost(&m, x, tp[x])); x = tp[x]; steps++; }
            assert(x == GW);
        }
        assert(tree_senders(tp, r) >= 1u && tree_senders(tp, r) <= pop32(r));
    }
    printf("ch12 tests: all passed\n");
    return 0;
}
