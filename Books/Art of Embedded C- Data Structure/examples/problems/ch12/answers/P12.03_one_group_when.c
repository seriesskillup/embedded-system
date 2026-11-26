/* P12.03 — sample answer. Try the problem first! */
#include "../P12.03_one_group_when/problem.h"

static uint8_t find(uint8_t *p, uint8_t x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }

int one_group_after(uint8_t n, const uint8_t *a, const uint8_t *b, int m)
{
    uint8_t parent[32], size[32], groups = n;
    for (uint8_t i = 0; i < n; i++) { parent[i] = i; size[i] = 1u; }
    for (int k = 0; k < m; k++) {
        uint8_t x = find(parent, a[k]), y = find(parent, b[k]);
        if (x != y) {
            if (size[x] < size[y]) { uint8_t t = x; x = y; y = t; }
            parent[y] = x; size[x] = (uint8_t)(size[x] + size[y]);
            groups--;
        }
        if (groups == 1u) return k;                               /* one group from this link on */
    }
    return -1;
}
