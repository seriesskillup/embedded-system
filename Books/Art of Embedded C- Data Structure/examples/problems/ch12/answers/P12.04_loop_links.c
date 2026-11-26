/* P12.04 — sample answer. Try the problem first! */
#include "../P12.04_loop_links/problem.h"

static uint8_t find(uint8_t *p, uint8_t x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }

int loop_links(uint8_t n, const uint8_t *a, const uint8_t *b, int m, int *out)
{
    uint8_t parent[32], size[32]; int c = 0;
    for (uint8_t i = 0; i < n; i++) { parent[i] = i; size[i] = 1u; }
    for (int k = 0; k < m; k++) {
        uint8_t x = find(parent, a[k]), y = find(parent, b[k]);
        if (x == y) { out[c++] = k; continue; }                   /* already one group: a loop */
        if (size[x] < size[y]) { uint8_t t = x; x = y; y = t; }
        parent[y] = x; size[x] = (uint8_t)(size[x] + size[y]);
    }
    return c;
}
