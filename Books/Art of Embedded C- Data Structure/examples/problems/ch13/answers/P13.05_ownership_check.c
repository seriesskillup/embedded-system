/* P13.05 — sample answer. Try the problem first! */
#include "../P13.05_ownership_check/problem.h"

int check_owner(const owner_row_t *rows, int n)
{
    for (int i = 0; i < n; i++) {
        const owner_row_t *r = &rows[i];
        bool two_writers = (r->writers & (r->writers - 1u)) != 0u;     /* more than one bit set */
        bool read_elsewhere = (r->readers & ~r->writers) != 0u;
        if (r->crit) continue;                                          /* every access protected */
        if (two_writers) return i;
        if (read_elsewhere && r->bits > 32u) return i;                  /* a torn read is possible */
    }
    return -1;
}
