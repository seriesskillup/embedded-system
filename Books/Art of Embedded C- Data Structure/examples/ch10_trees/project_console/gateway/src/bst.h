/* Chapter 10 — Search Trees and Tries. Portable C17, no heap allocation, no recursion.
 * §10.2 a binary search tree of node IDs in a pool; §10.3 walks with an explicit stack and a queue;
 * §10.4 a trie of command words with first-child / next-sibling links. */
#ifndef BST_H
#define BST_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* A sketch can size the pools with its own "bst_cfg.h" next to this file (the project uses 16 tree nodes). */
#if defined(__has_include)
#if __has_include("bst_cfg.h")
#include "bst_cfg.h"
#endif
#endif

#ifndef NIL8
#define NIL8 0xFFu                                     /* "no link", "no command" */
#endif

/* §10.2 / §10.3 binary search trees in a node pool; links are 8-bit indices (NIL8 = none).
 * A node: the 32-bit key (a node ID), its two links, and a byte for the user (the gateway's node number): 8 bytes. */
#ifndef TPOOL
#define TPOOL 255u                                     /* at most 255: the index 0xFF is NIL8 */
#endif
typedef uint32_t tkey_t;
typedef struct { tkey_t key; uint8_t left, right, num; } tnode_t;
typedef struct { tnode_t n[TPOOL]; uint8_t root, used, free_head; } tree_t;   /* free list linked through left */
void    tree_init(tree_t *t);
bool    bst_insert(tree_t *t, tkey_t key);             /* false if full or already present */
bool    bst_find(const tree_t *t, tkey_t key, uint8_t *steps);
uint8_t bst_index(const tree_t *t, tkey_t key);        /* the pool index of key, or NIL8 */
bool    bst_delete(tree_t *t, tkey_t key);             /* the removed record goes back on the free list */
bool    bst_next(const tree_t *t, tkey_t after, bool first, tkey_t *out);  /* the smallest key > after (or the smallest, if first) */
uint8_t tree_height(const tree_t *t);                  /* levels, by a level walk with a queue */
size_t  tree_inorder(const tree_t *t, tkey_t *out, size_t cap);    /* explicit stack, bounded */
size_t  tree_right_view(const tree_t *t, tkey_t *out, size_t cap); /* last node of each level */
void    bst_build_balanced(tree_t *t, const tkey_t *sorted, uint8_t n);

/* §10.4 a trie of command words: first-child / next-sibling links in a pool */
#ifndef TRIE_POOL
#define TRIE_POOL 128u
#endif
typedef struct { char c; uint8_t child, sibling, cmd; } trie_node_t;  /* cmd = NIL8: no word ends here */
typedef struct { trie_node_t n[TRIE_POOL]; uint8_t used; } trie_t;
void    trie_init(trie_t *t);
bool    trie_add(trie_t *t, const char *word, uint8_t cmd);
uint8_t trie_lookup(const trie_t *t, const char *s, bool allow_prefix, uint32_t *cmps);  /* NIL8: none or ambiguous */
/* the same lookup on a bare node array, for a trie built on the PC and kept in flash (node 0 = the root) */
uint8_t trie_lookup_nodes(const trie_node_t *n, const char *s, bool allow_prefix, uint32_t *cmps);
#endif
