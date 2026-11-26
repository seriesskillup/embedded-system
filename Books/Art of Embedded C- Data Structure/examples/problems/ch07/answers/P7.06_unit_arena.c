/* P7.06 — sample answer. Try the problem first! */
#include "../P7.06_unit_arena/problem.h"

int arena_alloc(arena_t *a, int units, uint8_t owner)
{
    int run = 0;                                       /* free units in a row, ending at i */
    for (int i = 0; i < 64; i++) {
        run = (a->owner[i] == 0u) ? run + 1 : 0;
        if (run == units) {
            int start = i - units + 1;
            for (int k = start; k <= i; k++) a->owner[k] = owner;
            return start;
        }
    }
    return -1;                                         /* no run is long enough */
}

int arena_free(arena_t *a, uint8_t owner)
{
    int n = 0;
    for (int i = 0; i < 64; i++) if (a->owner[i] == owner) { a->owner[i] = 0u; n++; }
    return n;
}
