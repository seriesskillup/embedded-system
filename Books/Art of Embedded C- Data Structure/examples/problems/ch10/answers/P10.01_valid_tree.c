/* P10.01 — sample answer. Try the problem first! */
#include "../P10.01_valid_tree/problem.h"

bool is_bst(const bnode_t *pool, uint8_t root)
{
    uint8_t stack[255]; int top = 0;                /* the path, at most 255 nodes */
    uint8_t i = root; bool first = true; uint32_t prev = 0;
    while (i != NONE || top > 0) {
        while (i != NONE) { stack[top++] = i; i = pool[i].left; }
        i = stack[--top];
        if (!first && pool[i].id <= prev) return false;   /* the in-order walk must strictly increase */
        prev = pool[i].id; first = false;
        i = pool[i].right;
    }
    return true;
}
