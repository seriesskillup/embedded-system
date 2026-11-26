/* P10.04 — sample answer. Try the problem first! */
#include "../P10.04_kth_smallest/problem.h"

bool kth_smallest(const bnode_t *pool, uint8_t root, size_t k, uint32_t *out)
{
    uint8_t stack[255]; int top = 0;
    uint8_t i = root;
    if (k == 0) return false;
    while (i != NONE || top > 0) {
        while (i != NONE) { stack[top++] = i; i = pool[i].left; }
        i = stack[--top];
        if (--k == 0) { *out = pool[i].id; return true; }   /* the k-th visit */
        i = pool[i].right;
    }
    return false;                                            /* fewer than k nodes */
}
