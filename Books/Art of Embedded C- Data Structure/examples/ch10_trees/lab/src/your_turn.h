/* Chapter 10 labs — the "Your turn" functions (src/your_turn.c). */
#ifndef YOUR_TURN_H
#define YOUR_TURN_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "bst.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Lab 10.1: the smallest and the largest key of a binary search tree, each by one path down.
 *           Return false (and leave *mn, *mx unchanged) if the tree is empty. */
bool yt_min_max(const tree_t *t, tkey_t *mn, tkey_t *mx);

/* Lab 10.2: the keys from the largest to the smallest, with an explicit stack and no recursion.
 *           Write at most cap keys to out; return the number of keys in the tree. */
size_t yt_inorder_desc(const tree_t *t, tkey_t *out, size_t cap);

/* Lab 10.3: the shortest form of the command 'word' that the trie n[] accepts as that command
 *           (trie_lookup_nodes with allow_prefix = true). Write it to out (at least 16 bytes) and return
 *           its length; return 0 if the word is not a command of the trie. */
size_t yt_shortest_form(const trie_node_t *n, const char *word, char *out);

#ifdef __cplusplus
}
#endif
#endif
