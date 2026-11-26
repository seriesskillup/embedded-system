/* P1.05 — sample answer. Try the problem first! */
#include "../P1.05_pack12/problem.h"

size_t pack12(const uint16_t *v, size_t n, uint8_t *out)
{
    size_t k = 0;
    for (size_t i = 0; i + 1u < n; i += 2u) {
        out[k++] = (uint8_t)(v[i] >> 4);                                   /* high 8 of the first */
        out[k++] = (uint8_t)(((v[i] & 0xFu) << 4) | (v[i + 1u] >> 8));    /* low 4 of the first, high 4 of the second */
        out[k++] = (uint8_t)v[i + 1u];                                     /* low 8 of the second */
    }
    return k;
}

uint16_t unpack12(const uint8_t *in, size_t i)
{
    const uint8_t *b = in + 3u * (i / 2u);                                 /* the pair of reading i */
    if ((i & 1u) == 0u) return (uint16_t)((b[0] << 4) | (b[1] >> 4));
    return (uint16_t)(((b[1] & 0xFu) << 8) | b[2]);
}
