/* Chapter 10 — the weak versions from the design-choice boxes. For tests and labs only. */
#ifndef CH10_CONTRAST_H
#define CH10_CONTRAST_H
#include "bst.h"
/* §10.3 recursive in-order walk, reporting the recursion depth */
size_t inorder_rec(const tree_t *t, uint8_t i, tkey_t *out, size_t k, uint32_t depth, uint32_t *max_depth);
/* §10.4 command lookup by a list of names and strcmp, counting character comparisons */
int    cmd_lookup_linear(const char *const *names, int n, const char *s, uint32_t *char_cmps);
#endif
