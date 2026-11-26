/* Chapter 10 — the weak versions from the design-choice boxes. For tests and labs only. */
#include "contrast.h"

/* Weak for firmware: the recursion depth is the tree height (up to 255 frames) */
size_t inorder_rec(const tree_t *t, uint8_t i, tkey_t *out, size_t k, uint32_t depth, uint32_t *max_depth)
{
    if (i == NIL8) return k;
    if (depth > *max_depth) *max_depth = depth;
    k = inorder_rec(t, t->n[i].left, out, k, depth + 1u, max_depth);
    out[k++] = t->n[i].key;
    return inorder_rec(t, t->n[i].right, out, k, depth + 1u, max_depth);
}

int cmd_lookup_linear(const char *const *names, int n, const char *s, uint32_t *char_cmps)
{
    for (int i = 0; i < n; i++) {
        const char *a = names[i], *b = s;
        for (;;) { (*char_cmps)++; if (*a != *b) break; if (*a == '\0') return i; a++; b++; }
    }
    return -1;
}
