/* P10.02 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

/* builds a random binary search tree of n distinct IDs in pool[], by insertion; returns the root */
static uint32_t qq = 11u;
static inline uint32_t rnd(void) { qq = qq * 1664525u + 1013904223u; return qq >> 8; }
static inline uint8_t build(bnode_t *pool, uint32_t *ids, int n, bool sorted)
{
    for (int i = 0; i < n; i++) { uint32_t x; bool dup; do { x = 0x2F31A000u + rnd() % 4000u; dup = false; for (int j = 0; j < i; j++) if (ids[j] == x) dup = true; } while (dup); ids[i] = x; }
    if (sorted) for (int i = 1; i < n; i++) for (int j = i; j > 0 && ids[j] < ids[j - 1]; j--) { uint32_t t = ids[j]; ids[j] = ids[j - 1]; ids[j - 1] = t; }
    uint8_t root = NONE;
    for (int i = 0; i < n; i++) {
        pool[i] = (bnode_t){ ids[i], NONE, NONE };
        uint8_t *link = &root;
        while (*link != NONE) link = (ids[i] < pool[*link].id) ? &pool[*link].left : &pool[*link].right;
        *link = (uint8_t)i;
    }
    return root;
}
static inline int cmp_u32(const void *a, const void *b) { uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b; return (x > y) - (x < y); }
static inline int height(const bnode_t *p, uint8_t r) { if (r == NONE) return 0; int a = height(p, p[r].left), b = height(p, p[r].right); return 1 + (a > b ? a : b); }

int main(void)
{
    bnode_t p[7]; uint8_t root = NONE; const uint32_t k[7] = { 50, 30, 70, 20, 40, 80, 45 };
    for (int i = 0; i < 7; i++) { p[i] = (bnode_t){ k[i], NONE, NONE }; uint8_t *l = &root; while (*l != NONE) l = k[i] < p[*l].id ? &p[*l].left : &p[*l].right; *l = (uint8_t)i; }
    uint32_t o[255], v = 0; CHECK(ids_in_range(p, root, 35, 60, o, 255, &v) == 3); CHECK(o[0] == 40 && o[1] == 45 && o[2] == 50);
    static bnode_t pool[255]; static uint32_t ids[255];
    for (int trial = 0; trial < 600; trial++) {
        int n = trial % 256; if (n > 255) n = 255;
        uint8_t r = n ? build(pool, ids, n, trial % 9 == 0) : NONE;
        uint32_t a = 0x2F31A000u + rnd() % 4000u, b = a + rnd() % 800u;
        uint32_t s[255]; int m = 0; for (int j = 0; j < n; j++) if (ids[j] >= a && ids[j] <= b) s[m++] = ids[j];
        qsort(s, (size_t)m, sizeof s[0], cmp_u32);
        v = 0; size_t cap = (trial % 5 == 0) ? 2u : 255u;
        size_t got = ids_in_range(pool, r, a, b, o, cap, &v);
        CHECK(got == (size_t)m);
        for (int j = 0; j < m && (size_t)j < cap; j++) CHECK(o[j] == s[j]);
        CHECK(v <= (uint32_t)(m + 2 * height(pool, r)));
    }
    return check_report("P10.02");
}
