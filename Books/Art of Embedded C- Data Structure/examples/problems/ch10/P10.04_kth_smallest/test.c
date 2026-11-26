/* P10.04 — tests. Build and run:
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
    bnode_t p[7]; uint8_t root = NONE; const uint32_t k7[7] = { 50, 30, 70, 20, 40, 80, 45 };
    for (int i = 0; i < 7; i++) { p[i] = (bnode_t){ k7[i], NONE, NONE }; uint8_t *l = &root; while (*l != NONE) l = k7[i] < p[*l].id ? &p[*l].left : &p[*l].right; *l = (uint8_t)i; }
    uint32_t x = 0; CHECK(kth_smallest(p, root, 1, &x) && x == 20); CHECK(kth_smallest(p, root, 4, &x) && x == 45);
    CHECK(kth_smallest(p, root, 7, &x) && x == 80); CHECK(!kth_smallest(p, root, 8, &x)); CHECK(!kth_smallest(p, root, 0, &x));
    static bnode_t pool[255]; static uint32_t ids[255];
    for (int trial = 0; trial < 400; trial++) {
        int n = 1 + trial % 255; uint8_t r = build(pool, ids, n, trial % 6 == 0);
        uint32_t s[255]; for (int j = 0; j < n; j++) s[j] = ids[j]; qsort(s, (size_t)n, sizeof s[0], cmp_u32);
        for (int rep = 0; rep < 5; rep++) { size_t k = 1 + rnd() % (uint32_t)(n + 2);
            bool ok = kth_smallest(pool, r, k, &x); CHECK(ok == (k <= (size_t)n)); if (ok && k <= (size_t)n) CHECK(x == s[k - 1]); }
    }
    return check_report("P10.04");
}
