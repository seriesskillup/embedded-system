/* P3.01 — sample answer. Try the problem first! */
#include "../P3.01_compact_ids/problem.h"

size_t compact_nonzero(uint8_t *ch, size_t n)
{
    size_t k = 0;                                 /* ch[0..k) = the non-zero IDs, in order */
    for (size_t i = 0; i < n; i++)
        if (ch[i] != 0u) ch[k++] = ch[i];
    for (size_t i = k; i < n; i++) ch[i] = 0u;    /* clear the tail */
    return k;
}
