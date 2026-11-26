/* P10.02 — sample answer. Try the problem first! */
#include "../P10.02_id_range/problem.h"

size_t ids_in_range(const bnode_t *pool, uint8_t root, uint32_t a, uint32_t b, uint32_t *out, size_t cap, uint32_t *visited)
{
    uint8_t stack[255]; int top = 0; size_t k = 0;
    uint8_t i = root;
    while (i != NONE || top > 0) {
        while (i != NONE) {                          /* go left, but only into subtrees that can hold IDs >= a */
            (*visited)++;
            stack[top++] = i;
            i = (pool[i].id > a) ? pool[i].left : NONE;
        }
        i = stack[--top];
        uint32_t x = pool[i].id;
        if (x > b) break;                            /* all later IDs are larger still */
        if (x >= a) { if (k < cap) out[k] = x; k++; }
        i = (x < b) ? pool[i].right : NONE;          /* go right only if IDs <= b can be there */
    }
    return k;
}
