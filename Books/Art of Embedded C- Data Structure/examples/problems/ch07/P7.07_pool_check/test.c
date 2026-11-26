/* P7.07 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static void init(pool_t *p) { p->free_list = NULL; for (int i = (int)POOL_BLOCKS - 1; i >= 0; i--) { p->mem[i].next = p->free_list; p->free_list = &p->mem[i]; p->in_use[i] = 0; } p->free_now = p->free_min = POOL_BLOCKS; }
static void *take(pool_t *p) { pool_block_t *b = p->free_list; if (!b) return NULL; p->free_list = b->next; p->in_use[b - p->mem] = 1; p->free_now--; return b; }
static void give(pool_t *p, void *v) { pool_block_t *b = v; p->in_use[b - p->mem] = 0; b->next = p->free_list; p->free_list = b; p->free_now++; }

int main(void)
{
    static pool_t p; init(&p); CHECK(pool_check(&p));
    void *a = take(&p), *b = take(&p); CHECK(pool_check(&p));
    give(&p, a); CHECK(pool_check(&p));
    give(&p, a); CHECK(!pool_check(&p));                       /* a double free: a is on the list twice, and a loop */
    init(&p); a = take(&p); p.free_now++; CHECK(!pool_check(&p)); /* a wrong count */
    init(&p); a = take(&p); p.in_use[0] = 0; CHECK(!pool_check(&p));  /* in use, but flagged free */
    init(&p); p.mem[3].next = (pool_block_t *)((char *)&p.mem[5] + 4); CHECK(!pool_check(&p));   /* not a block start */
    init(&p); int x; p.mem[7].next = (pool_block_t *)(void *)&x; CHECK(!pool_check(&p));        /* not from this pool */
    init(&p); p.mem[7].next = &p.mem[2]; CHECK(!pool_check(&p));                                 /* a loop */
    init(&p); for (int i = 0; i < 8; i++) (void)take(&p); CHECK(p.free_list == NULL && pool_check(&p));
    (void)b;
    uint32_t r = 1u;
    for (int trial = 0; trial < 5000; trial++) {
        init(&p); void *held[8]; int n = 0;
        for (int k = 0; k < 30; k++) { r = r * 1664525u + 1013904223u;
            if ((r >> 30) & 1u) { void *v = take(&p); if (v) held[n++] = v; } else if (n) { int j = (int)((r >> 8) % (uint32_t)n); give(&p, held[j]); held[j] = held[--n]; } }
        CHECK(pool_check(&p));
    }
    return check_report("P7.07");
}
