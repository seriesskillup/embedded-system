/* P4.08 — Check the ownership table. Write your solution here (see README.md). */
#include "problem.h"

int check_owners(const access_t *acc, int n, uint8_t *flags, int nvars)
{
    (void)acc; (void)n;
    for (int v = 0; v < nvars; v++) flags[v] = 0;             /* your code */
    return 0;
}
