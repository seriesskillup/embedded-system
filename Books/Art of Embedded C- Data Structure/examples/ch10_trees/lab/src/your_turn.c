/* Chapter 10 labs — YOUR TURN.
 * This is the only file you change for the lab tasks. Each function starts as a simple version,
 * so the sketch builds and runs as it is. The menu runs your version next to the book's.
 * Sample answers, with the reason for each result: the Lab Manual of Chapter 10
 * (Rev-0/Lab-Manual/ch-10_lab-manual.md).
 * No board yet? pc/check_your_turn.c checks on the PC that your functions give the right results.
 */
#include "your_turn.h"

/* ---- Lab 10.1, your turn: the smallest and the largest ID ---- */
bool yt_min_max(const tree_t *t, tkey_t *mn, tkey_t *mx)
{
    if (t->root == NIL8) return false;
    *mn = *mx = t->n[t->root].key;                 /* replace: this is only the root */
    return true;
}

/* ---- Lab 10.2, your turn: the largest ID first, without recursion ---- */
size_t yt_inorder_desc(const tree_t *t, tkey_t *out, size_t cap)
{
    (void)t; (void)out; (void)cap;
    return 0;                                      /* replace: the in-order walk, with left and right swapped */
}

/* ---- Lab 10.3, your turn: the shortest form of a command ---- */
size_t yt_shortest_form(const trie_node_t *n, const char *word, char *out)
{
    (void)n;
    size_t k = 0;
    while (word[k] != '\0' && k < 15u) { out[k] = word[k]; k++; }   /* replace: this is the whole word */
    out[k] = '\0';
    return k;
}
