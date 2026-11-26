/* P2.09 — sample answer. Try the problem first! */
#include "../P2.09_all_subsets/problem.h"

int all_subsets(int n, uint8_t out[256])
{
    int m = 1 << n;                           /* 2^n combinations */
    for (int s = 0; s < m; s++) out[s] = (uint8_t)s;   /* bit k of s = option k */
    return m;
}
