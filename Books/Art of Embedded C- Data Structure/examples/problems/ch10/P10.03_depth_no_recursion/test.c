/* P10.03 — tests. Build and run:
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
static void widths(const bnode_t *p, uint8_t r, int d, int *w) { if (r == NONE) return; w[d]++; widths(p, p[r].left, d + 1, w); widths(p, p[r].right, d + 1, w); }

int main(void)
{
    bnode_t p[7]; uint8_t root = NONE; const uint32_t k[7] = { 50, 30, 70, 20, 40, 80, 45 };
    for (int i = 0; i < 7; i++) { p[i] = (bnode_t){ k[i], NONE, NONE }; uint8_t *l = &root; while (*l != NONE) l = k[i] < p[*l].id ? &p[*l].left : &p[*l].right; *l = (uint8_t)i; }
    uint8_t w = 9; CHECK(tree_depth(p, root, &w) == 4 && w == 3);
    CHECK(tree_depth(p, NONE, &w) == 0 && w == 0);
    static bnode_t pool[255]; static uint32_t ids[255];
    for (int trial = 0; trial < 600; trial++) {
        int n = 1 + trial % 255; uint8_t r = build(pool, ids, n, trial % 5 == 0);
        int ws[256] = {0}; widths(pool, r, 0, ws); int mw = 0; for (int d = 0; d < 256; d++) if (ws[d] > mw) mw = ws[d];
        CHECK(tree_depth(pool, r, &w) == height(pool, r) && w == mw);
    }
    return check_report("P10.03");
}
