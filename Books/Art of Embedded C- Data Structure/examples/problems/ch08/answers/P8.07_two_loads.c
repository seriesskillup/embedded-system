/* P8.07 — sample answer. Try the problem first! */
#include "../P8.07_two_loads/problem.h"

#define SLOTS 512u
static uint16_t key[SLOTS], first[SLOTS];
static uint8_t used[SLOTS];

static uint32_t home(uint16_t v) { return ((uint32_t)v * 2654435769u) >> 23; }   /* the top 9 bits */

bool two_loads(const uint16_t *ma, size_t n, uint16_t budget, size_t *i, size_t *j)
{
    for (uint32_t s = 0; s < SLOTS; s++) used[s] = 0u;
    for (size_t q = 0; q < n; q++) {
        if (ma[q] <= budget) {                                       /* look up budget - ma[q] */
            uint16_t want = (uint16_t)(budget - ma[q]);
            for (uint32_t s = home(want); used[s]; s = (s + 1u) & (SLOTS - 1u))
                if (key[s] == want) { *i = first[s]; *j = q; return true; }
        }
        uint32_t s = home(ma[q]);                                    /* insert ma[q], keep its first index */
        while (used[s] && key[s] != ma[q]) s = (s + 1u) & (SLOTS - 1u);
        if (!used[s]) { used[s] = 1u; key[s] = ma[q]; first[s] = (uint16_t)q; }
    }
    return false;
}
