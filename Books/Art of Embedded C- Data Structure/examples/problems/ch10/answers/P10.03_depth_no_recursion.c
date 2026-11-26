/* P10.03 — sample answer. Try the problem first! */
#include "../P10.03_depth_no_recursion/problem.h"

uint8_t tree_depth(const bnode_t *pool, uint8_t root, uint8_t *widest)
{
    uint8_t q[255]; size_t head = 0, tail = 0; uint8_t h = 0;
    *widest = 0;
    if (root == NONE) return 0;
    q[tail++] = root;                                /* every node enters the queue once: 255 places are enough */
    while (head < tail) {
        size_t level_end = tail;                     /* the nodes before level_end form one level */
        if (level_end - head > *widest) *widest = (uint8_t)(level_end - head);
        h++;
        while (head < level_end) {
            uint8_t i = q[head++];
            if (pool[i].left != NONE)  q[tail++] = pool[i].left;
            if (pool[i].right != NONE) q[tail++] = pool[i].right;
        }
    }
    return h;
}
