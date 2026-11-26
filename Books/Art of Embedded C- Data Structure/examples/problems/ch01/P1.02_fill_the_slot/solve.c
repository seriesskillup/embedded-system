/* P1.02 — Two packets that fill the slot. Write your solution here (see README.md). */
#include "problem.h"

bool pair_for(const uint16_t *len, size_t n, uint32_t space, size_t *i, size_t *j)
{
    for (size_t a = 0; a < n; a++)                            /* your code: this is O(n^2) */
        for (size_t b = a + 1u; b < n; b++)
            if ((uint32_t)len[a] + len[b] == space) { *i = a; *j = b; return true; }
    return false;
}
