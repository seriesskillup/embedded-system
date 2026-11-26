/* P8.06 — sample answer. Try the problem first! */
#include "../P8.06_hash_quality/problem.h"

void hash_quality(const uint32_t *ids, size_t n, unsigned bits, uint32_t *used, uint32_t *max_load)
{
    uint16_t count[1u << 10] = { 0 };                     /* one counter per slot: the slot is the index */
    for (size_t i = 0; i < n; i++) count[hash_mix32(ids[i], bits)]++;
    *used = 0; *max_load = 0;
    for (uint32_t s = 0; s < (1u << bits); s++) {
        if (count[s]) (*used)++;
        if (count[s] > *max_load) *max_load = count[s];
    }
}
