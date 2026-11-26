/* P7.06 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    arena_t a; memset(&a, 0, sizeof a);
    CHECK(arena_alloc(&a, 4, 1) == 0 && arena_alloc(&a, 4, 2) == 4 && arena_free(&a, 1) == 4);
    CHECK(arena_alloc(&a, 2, 3) == 0 && arena_alloc(&a, 5, 4) == 8);
    CHECK(arena_alloc(&a, 64, 5) == -1 && arena_free(&a, 9) == 0);
    memset(&a, 0, sizeof a); CHECK(arena_alloc(&a, 64, 7) == 0 && arena_free(&a, 7) == 64);
    uint8_t ref[64]; memset(ref, 0, 64); memset(&a, 0, sizeof a); uint32_t r = 17u;
    for (int t = 0; t < 50000; t++) {
        r = r * 1664525u + 1013904223u;
        uint8_t owner = (uint8_t)(1u + (r >> 8) % 20u);
        if ((r >> 30) != 0u) {
            int units = 1 + (int)((r >> 12) % 12u), want = -1, run = 0;
            for (int i = 0; i < 64; i++) { run = ref[i] ? 0 : run + 1; if (run == units) { want = i - units + 1; break; } }
            CHECK(arena_alloc(&a, units, owner) == want);
            if (want >= 0) memset(ref + want, owner, (size_t)units);
        } else {
            int want = 0; for (int i = 0; i < 64; i++) if (ref[i] == owner) { ref[i] = 0; want++; }
            CHECK(arena_free(&a, owner) == want);
        }
        CHECK(memcmp(ref, a.owner, 64) == 0);
    }
    return check_report("P7.06");
}
