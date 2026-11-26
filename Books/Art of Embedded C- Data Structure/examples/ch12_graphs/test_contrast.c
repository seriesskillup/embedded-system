/* Chapter 12 — the numbers of the design-choice tables, on the sample field of Figure 12.2.
 * gcc -std=c17 -Wall -Wextra test_contrast.c contrast.c graphs.c hashcrc.c crc16_table.c -o tc && ./tc
 */
#include <stdio.h>
#include <string.h>
#include "contrast.h"

int main(void)
{
    mesh_t m; field_mesh(&m);
    uint8_t oneway = mesh_links(&m);
    uint32_t links = 0; for (uint8_t v = 0; v < MESH_N; v++) links += pop32(m.link[v]);
    printf("12.2 the field: %u links, %u one-way report\n", links / 2u, oneway);

    /* §12.2 three forms */
    mesh8_t b; mesh8_from(&b, &m); meshcsr_t c; csr_from(&c, &m);
    uint32_t ops8 = 0, opsc = 0; uint8_t d8 = mesh8_degree(&b, 5, &ops8);
    uint32_t o8c = 0; uint8_t c8 = mesh8_common(&b, 5, 10, &o8c);
    uint8_t cc = csr_common(&c, 5, 10, &opsc);
    printf("12.2 RAM: link bit matrix %zu B (with the reports %zu B), byte matrix %zu B, CSR %u B for %u entries\n",
           sizeof m.link, sizeof m, sizeof b, (unsigned)(MESH_N + 1u + 2u * c.m), c.m);
    printf("12.2 degree of node 5: bits 1 popcount = %u; bytes %u reads = %u\n", pop32(m.link[5]), ops8, d8);
    printf("12.2 common neighbours of 5 and 10: bits 1 AND + popcount = %u; bytes %u reads = %u; CSR %u steps = %u\n",
           pop32(m.link[5] & m.link[10]), o8c, c8, opsc, cc);

    /* §12.2.1 a walk over node IDs */
    idlink_t il[MESH_EMAX]; uint8_t nl = 0;
    for (uint8_t i = 0; i < MESH_N; i++) for (uint8_t j = (uint8_t)(i + 1u); j < MESH_N; j++)
        if (m.link[i] & BIT(j)) { il[nl].a = 0x2F31A000u + 16u * i; il[nl].b = 0x2F31A000u + 16u * j; nl++; }
    uint32_t ol = 0, oh = 0;
    uint8_t rl = walk_ids_list(il, nl, 0x2F31A000u + 16u * GW, &ol), rh = walk_ids_hash(il, nl, 0x2F31A000u + 16u * GW, &oh);
    printf("12.2.1 walk over 32-bit IDs, %u links: list of seen IDs %u reached, %u compares; hash set %u reached, %u probes\n",
           nl, rl, ol, rh, oh);

    /* §12.3 groups: a walk from each, union-find, and union-find with no balance */
    uint8_t label[MESH_N]; uf_t u;
    printf("12.3 groups of the field: walk %u, union-find %u\n", groups_by_walk(&m, label), mesh_groups(&m, &u));
    ufn_t n; ufn_init(&n); uint32_t steps = 0;
    for (uint8_t i = 1; i < MESH_N; i++) (void)ufn_union(&n, (uint8_t)(i - 1u), i, &steps);   /* a chain: each root below the next */
    uint32_t s0 = steps; (void)ufn_find(&n, 0, &steps);
    uf_init(&u, MESH_N); for (uint8_t i = 1; i < MESH_N; i++) (void)uf_union(&u, (uint8_t)(i - 1u), i);
    printf("12.3 16 unions along a chain: no balance: deepest %u, find(0) %u steps; union by size: deepest %u\n",
           uf_max_depth(n.parent), steps - s0, uf_max_depth(u.parent));
    uf_init(&u, MESH_N);                                   /* the worst case for union by size: equal groups joined */
    for (uint8_t w = 1; w < 16u; w *= 2u) for (uint8_t i = 0; i + w < 16u; i = (uint8_t)(i + 2u * w)) (void)uf_union(&u, i, (uint8_t)(i + w));
    printf("12.3 union by size, equal groups joined pairwise: deepest %u (log2 16)\n", uf_max_depth(u.parent));
    mesh_t cut = m; field_cut(&cut);
    uint8_t hh[MESH_N], pp[MESH_N]; uint32_t r = mesh_bfs(&cut, GW, hh, pp);
    printf("12.3 a barrier between columns 1 and 2: %u groups; the gateway reaches %u vertices; cut off:", mesh_groups(&cut, &u), pop32(r));
    for (uint8_t v = 0; v < 16u; v++) if (!(r & BIT(v))) printf(" %u", v);
    printf("\n");

    /* §12.4 broadcast: flooding, the tree of fewest hops, the tree of least cost */
    uint8_t hops[MESH_N], par[MESH_N], mp[MESH_N], s; uint16_t rx; medge_t e[MESH_EMAX];
    r = mesh_bfs(&m, GW, hops, par);
    uint16_t mc = mesh_mst(&m, e, mp);
    flood(&m, &s, &rx);
    uint8_t hmax = 0, mdepth = 0;
    for (uint8_t v = 0; v < MESH_N; v++) {
        if (hops[v] != M_NONE && hops[v] > hmax) hmax = hops[v];
        uint8_t k = 0, y = v; while (mp[y] != M_NONE) { y = mp[y]; k++; } if (k > mdepth) mdepth = k;
    }
    printf("12.4 flooding: %u sends, %u receptions\n", s, rx);
    printf("12.4 tree of fewest hops: %u senders, link cost %u, deepest %u hops\n", tree_senders(par, r), tree_cost(&m, par), hmax);
    printf("12.4 tree of least cost:  %u senders, link cost %u, deepest %u hops\n", tree_senders(mp, r), mc, mdepth);
    return 0;
}
