/* P10.01 — tests. Build and run:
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
    bnode_t p[3] = { {50, 1, NONE}, {30, NONE, 2}, {60, NONE, NONE} };
    CHECK(!is_bst(p, 0)); p[2].id = 40; CHECK(is_bst(p, 0)); p[2].id = 30; CHECK(!is_bst(p, 0));
    CHECK(is_bst(p, NONE));
    static bnode_t pool[255]; static uint32_t ids[255];
    for (int trial = 0; trial < 600; trial++) {
        int n = 1 + trial % 255; uint8_t r = build(pool, ids, n, trial % 7 == 0);
        CHECK(is_bst(pool, r));
        int i = (int)(rnd() % (uint32_t)n);                       /* break it: change one ID */
        uint32_t old = pool[i].id; pool[i].id = 0x2F31A000u + rnd() % 4000u;
        uint32_t s[255]; for (int j = 0; j < n; j++) s[j] = pool[j].id; qsort(s, (size_t)n, sizeof s[0], cmp_u32);
        /* is it still a search tree? the reference: an in-order walk by recursion (fine on a PC) */
        uint32_t w[255]; int k = 0; uint8_t st[255]; int top = 0; uint8_t x = r;
        while (x != NONE || top) { while (x != NONE) { st[top++] = x; x = pool[x].left; } x = st[--top]; w[k++] = pool[x].id; x = pool[x].right; }
        bool want = true; for (int j = 1; j < n; j++) if (w[j] <= w[j - 1]) want = false;
        CHECK(is_bst(pool, r) == want);
        pool[i].id = old;
    }
    return check_report("P10.01");
}
