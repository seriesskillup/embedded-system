/* P6.07 — sample answer. Try the problem first! */
#include "../P6.07_menu_count/problem.h"

size_t menu_count(const item_t *m)
{
    size_t n = 0;
    for (; m != NULL; m = m->next)                /* same level: a loop            */
        n += 1u + menu_count(m->child);           /* one level down: one call deeper */
    return n;
}
