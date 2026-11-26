/* P8.09 — sample answer. Try the problem first! */
#include "../P8.09_longest_run/problem.h"

#define SL 2048u                                      /* at least 2 x 1000 */
static uint16_t key[SL]; static uint8_t used[SL];
static uint32_t home(uint32_t v) { return (v * 2654435769u) >> 21; }   /* the top 11 bits */
static bool has(uint32_t v)
{
    if (v > 65535u) return false;
    for (uint32_t s = home(v); used[s]; s = (s + 1u) & (SL - 1u)) if (key[s] == v) return true;
    return false;
}

uint32_t longest_run(const uint16_t *seq, size_t n)
{
    for (uint32_t s = 0; s < SL; s++) used[s] = 0u;
    for (size_t i = 0; i < n; i++) {
        uint32_t s = home(seq[i]);
        while (used[s] && key[s] != seq[i]) s = (s + 1u) & (SL - 1u);
        used[s] = 1u; key[s] = seq[i];
    }
    uint32_t best = 0;
    for (uint32_t s = 0; s < SL; s++) {
        if (!used[s] || (key[s] > 0u && has(key[s] - 1u))) continue;   /* not the start of a run */
        uint32_t len = 1;
        while (has((uint32_t)key[s] + len)) len++;
        if (len > best) best = len;
    }
    return best;
}
