/* Chapter 10 labs — check your "Your turn" functions on the PC (no board needed).
 *   cd examples/ch10_trees/lab/pc
 *   gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/bst.c -o check && ./check
 * Each task prints "correct" or "WRONG" with a hint. Speed is measured on the board, not here.
 */
#include <stdio.h>
#include <string.h>
#include "your_turn.h"

static void report(const char *lab, int ok, const char *hint)
{
    printf("%s: %s", lab, ok ? "correct\n" : "WRONG");
    if (!ok) printf("  (%s)\n", hint);
}

static uint32_t rs = 10u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    /* Lab 10.1 */
    int ok = 1;
    { tree_t t; tree_init(&t); tkey_t a = 1, b = 2; if (yt_min_max(&t, &a, &b) || a != 1 || b != 2) ok = 0; }
    for (int r = 0; r < 500 && ok; r++) {
        tree_t t; tree_init(&t); int n = 1 + (int)(rnd() % 100u); tkey_t mn = 0xFFFFFFFFu, mx = 0;
        for (int i = 0; i < n; i++) { tkey_t k = rnd(); if (bst_insert(&t, k)) { if (k < mn) mn = k; if (k > mx) mx = k; } }
        tkey_t a, b; if (!yt_min_max(&t, &a, &b) || a != mn || b != mx) ok = 0;
    }
    report("Lab 10.1 yt_min_max", ok, "the smallest: from the root, follow left while there is a left child; the largest: follow right; false for an empty tree");

    /* Lab 10.2 */
    ok = 1;
    for (int r = 0; r < 500 && ok; r++) {
        tree_t t; tree_init(&t); int n = (int)(rnd() % 255u);
        if (r % 5 == 0) for (int i = 0; i < n; i++) (void)bst_insert(&t, (tkey_t)i);        /* a chain */
        else            for (int i = 0; i < n; i++) (void)bst_insert(&t, rnd() % 1000u);
        tkey_t up[255], down[255]; size_t a = tree_inorder(&t, up, 255);
        size_t cap = (r % 7 == 0) ? 3u : 255u;
        size_t b = yt_inorder_desc(&t, down, cap);
        if (a != b) ok = 0;
        for (size_t i = 0; i < a && i < cap && ok; i++) if (down[i] != up[a - 1u - i]) ok = 0;
    }
    report("Lab 10.2 yt_inorder_desc", ok, "the walk of Listing 10.2 with left and right swapped: push and go right, then pop, visit, go left; count every key, write at most cap");

    /* Lab 10.3 */
    ok = 1;
    { trie_t tr; trie_init(&tr);
      const char *w[9] = { "list", "log", "node", "remove", "save", "stat", "status", "time", "timers" };
      const char *want[9] = { "li", "lo", "n", "r", "sa", "stat", "statu", "time", "timer" };
      for (uint8_t i = 0; i < 9; i++) (void)trie_add(&tr, w[i], i);
      for (int i = 0; i < 9; i++) { char out[16]; size_t k = yt_shortest_form(tr.n, w[i], out);
          if (k != strlen(want[i]) || strcmp(out, want[i]) != 0) ok = 0; }
      char out[16]; if (yt_shortest_form(tr.n, "lis", out) != 0 || yt_shortest_form(tr.n, "xyz", out) != 0) ok = 0;
      trie_t t2; trie_init(&t2); (void)trie_add(&t2, "a", 0); (void)trie_add(&t2, "ab", 1); (void)trie_add(&t2, "abc", 2);
      if (yt_shortest_form(t2.n, "a", out) != 1 || yt_shortest_form(t2.n, "ab", out) != 2 || yt_shortest_form(t2.n, "abc", out) != 3) ok = 0; }
    report("Lab 10.3 yt_shortest_form", ok, "try the beginnings of the word, 1 letter, 2 letters ...: the first one that trie_lookup_nodes(n, it, true, NULL) maps to the word's own command; 0 if the word is not a command");

    return 0;
}
