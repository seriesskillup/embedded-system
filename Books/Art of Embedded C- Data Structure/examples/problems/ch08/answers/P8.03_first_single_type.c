/* P8.03 — sample answer. Try the problem first! */
#include "../P8.03_first_single_type/problem.h"

int first_single(const uint8_t *t, size_t n)
{
    uint16_t count[256] = { 0 };                     /* the type byte is the index */
    for (size_t i = 0; i < n; i++) if (count[t[i]] < 2u) count[t[i]]++;   /* 2 means "more than once" */
    for (size_t i = 0; i < n; i++) if (count[t[i]] == 1u) return (int)i;
    return -1;
}
