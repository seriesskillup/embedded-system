/* P8.04 — sample answer. Try the problem first! */
#include "../P8.04_same_types/problem.h"

bool same_types(const uint8_t *a, size_t na, const uint8_t *b, size_t nb)
{
    if (na != nb) return false;
    int32_t diff[256] = { 0 };
    for (size_t i = 0; i < na; i++) { diff[a[i]]++; diff[b[i]]--; }
    for (int v = 0; v < 256; v++) if (diff[v] != 0) return false;
    return true;
}
