/* P1.03 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t rs = 11u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
int main(void)
{
    static uint8_t mem[100]; arena_t a; arena_init(&a, mem, sizeof mem);
    uint8_t *p = arena_alloc(&a, 3); size_t m = arena_mark(&a);
    uint8_t *q = arena_alloc(&a, 8); arena_release(&a, m); uint8_t *r = arena_alloc(&a, 8);
    CHECK(p == mem && m == 3u && q == mem + 4 && r == mem + 4 && a.peak == 12u);
    CHECK(arena_alloc(&a, 89) == NULL && arena_alloc(&a, 88) == mem + 12 && arena_alloc(&a, 1) == NULL && a.peak == 100u);
    arena_release(&a, 0); CHECK(arena_alloc(&a, 100) == mem && arena_alloc(&a, 0) != NULL);
    for (int t = 0; t < 2000; t++) {                           /* nested marks against a model */
        static uint8_t big[4096]; arena_init(&a, big, 4096); size_t used = 0, peak = 0, marks[16]; int nm = 0;
        for (int k = 0; k < 50; k++) {
            uint32_t c = rnd() % 3u;
            if (c == 0 && nm < 16) { marks[nm++] = arena_mark(&a); CHECK(marks[nm - 1] == used); }
            else if (c == 1 && nm > 0) { arena_release(&a, marks[--nm]); used = marks[nm]; }
            else { size_t n = rnd() % 300u; size_t at = (used + 3u) & ~(size_t)3u; uint8_t *x = arena_alloc(&a, n);
                   if (at + n <= 4096u) { CHECK(x == big + at); used = at + n; if (used > peak) peak = used; } else CHECK(x == NULL); }
        }
        CHECK(a.peak == peak);
    }
    return check_report("P1.03");
}
