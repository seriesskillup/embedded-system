/* P1.06 — sample answer. Try the problem first! */
#include "../P1.06_delta_table/problem.h"

bool delta_pack(const uint16_t *in, size_t n, uint16_t *base, int8_t *delta)
{
    for (size_t i = 0; i < n; i++) {
        if (i % 16u == 0u) { base[i / 16u] = in[i]; delta[i] = 0; continue; }   /* a full value every 16 entries */
        int d = (int)in[i] - (int)in[i - 1u];
        if (d < -128 || d > 127) return false;
        delta[i] = (int8_t)d;
    }
    return true;
}

uint16_t delta_get(const uint16_t *base, const int8_t *delta, size_t i)
{
    size_t k = i / 16u * 16u;
    int v = base[i / 16u];
    for (size_t j = k + 1u; j <= i; j++) v += delta[j];                    /* at most 15 additions */
    return (uint16_t)v;
}
