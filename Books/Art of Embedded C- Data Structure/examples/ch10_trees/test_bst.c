/* Chapter 10 — host-test of the search tree, the walks and the trie.
 * gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_bst.c bst.c -o t && ./t
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"

static int cmp_key(const void *a, const void *b) { tkey_t x = *(const tkey_t *)a, y = *(const tkey_t *)b; return (x > y) - (x < y); }

int main(void)
{
    srand(10);
    /* §10.2 / §10.3 BST against a sorted reference, with deletes; removed records are reused */
    for (int trial = 0; trial < 1000; trial++) {
        tree_t t; tree_init(&t); tkey_t ref[300]; int nr = 0;
        for (int op = 0; op < 600; op++) {
            tkey_t k = 0x2F31A000u + (tkey_t)(rand() % 300);
            bool present = false; for (int i = 0; i < nr; i++) if (ref[i] == k) present = true;
            if (rand() % 3 == 0) { assert(bst_delete(&t, k) == present); if (present) { for (int i = 0; i < nr; i++) if (ref[i] == k) { ref[i] = ref[--nr]; break; } } }
            else { bool ok = bst_insert(&t, k); assert(ok == !present); if (ok) ref[nr++] = k; }   /* never full: records are reused */
        }
        qsort(ref, (size_t)nr, sizeof ref[0], cmp_key);
        tkey_t out[255]; size_t k = tree_inorder(&t, out, 255);
        assert(k == (size_t)nr && memcmp(out, ref, (size_t)nr * sizeof ref[0]) == 0);
        for (int i = 0; i < nr; i++) { assert(bst_find(&t, ref[i], NULL)); assert(t.n[bst_index(&t, ref[i])].key == ref[i]); }
        tkey_t x; bool more = bst_next(&t, 0, true, &x); int i = 0;          /* bst_next walks the keys in order */
        while (more) { assert(i < nr && x == ref[i]); i++; more = bst_next(&t, x, false, &x); }
        assert(i == nr);
    }
    { tkey_t s[255]; for (int i = 0; i < 255; i++) s[i] = (tkey_t)i; tree_t t; bst_build_balanced(&t, s, 255);
      assert(tree_height(&t) == 8); tkey_t out[255]; assert(tree_inorder(&t, out, 255) == 255 && memcmp(out, s, sizeof s) == 0); }
    { /* the book's tree (a) of Figure 10.2 and Table 10.5: the pool, the right view, Table 10.6 (remove 30) */
      tree_t t; tree_init(&t); const tkey_t k[] = { 0x50, 0x30, 0x70, 0x20, 0x40, 0x80, 0x45 }; for (int i = 0; i < 7; i++) bst_insert(&t, k[i]);
      assert(t.root == 0 && t.n[0].left == 1 && t.n[0].right == 2 && t.n[2].left == NIL8 && t.n[2].right == 5 && t.n[4].right == 6);
      uint8_t st; assert(bst_find(&t, 0x45, &st) && st == 4); assert(tree_height(&t) == 4);
      tkey_t rv[8]; size_t n = tree_right_view(&t, rv, 8); assert(n == 4 && rv[0] == 0x50 && rv[1] == 0x70 && rv[2] == 0x80 && rv[3] == 0x45);
      assert(bst_insert(&t, 0x35) && t.n[4].left == 7); assert(bst_delete(&t, 0x35));   /* Check yourself 1: 35 goes left of 40 */
      assert(bst_delete(&t, 0x30)); tkey_t out[8]; assert(tree_inorder(&t, out, 8) == 6);
      const tkey_t want[6] = { 0x20, 0x40, 0x45, 0x50, 0x70, 0x80 }; assert(memcmp(out, want, sizeof want) == 0);
      tkey_t sorted[7] = { 0x20, 0x30, 0x40, 0x45, 0x50, 0x70, 0x80 }; bst_build_balanced(&t, sorted, 7);
      assert(tree_height(&t) == 3 && t.n[t.root].key == 0x45); }
    { tree_t t; tree_init(&t); for (tkey_t i = 0; i < 16; i++) bst_insert(&t, i); assert(tree_height(&t) == 16);
      tkey_t s[16]; for (int i = 0; i < 16; i++) s[i] = (tkey_t)i; bst_build_balanced(&t, s, 16); assert(tree_height(&t) == 5); }
    /* §10.4 trie: the nine commands of the gateway's console (Figure 10.4, Table 10.10) */
    { trie_t tr; trie_init(&tr);
      const char *w[] = { "list", "log", "node", "remove", "save", "stat", "status", "time", "timers" };
      for (uint8_t i = 0; i < 9; i++) assert(trie_add(&tr, w[i], i));
      printf("trie of the 9 commands: %u nodes, %u bytes\n", tr.used, (unsigned)(tr.used * sizeof(trie_node_t)));
      assert(tr.used == 32);                                   /* 31 letter nodes and the root: 128 bytes */
      for (uint8_t i = 0; i < 9; i++) assert(trie_lookup(&tr, w[i], false, NULL) == i);
      uint32_t c = 0; assert(trie_lookup(&tr, "sa", true, &c) == 4 && c == 5);   /* Table 10.10: 5 comparisons */
      assert(trie_lookup(&tr, "li", true, NULL) == 0 && trie_lookup(&tr, "lo", true, NULL) == 1);
      assert(trie_lookup(&tr, "n", true, NULL) == 2 && trie_lookup(&tr, "r", true, NULL) == 3);
      assert(trie_lookup(&tr, "timer", true, NULL) == 8);
      assert(trie_lookup(&tr, "stat", true, NULL) == 5 && trie_lookup(&tr, "statu", true, NULL) == 6);
      const char *amb[] = { "l", "s", "st", "sta", "t", "ti", "tim", "" };
      for (int i = 0; i < 8; i++) assert(trie_lookup(&tr, amb[i], true, NULL) == NIL8);
      assert(trie_lookup(&tr, "time", true, NULL) == 7);       /* a full word wins */
      assert(trie_lookup(&tr, "saxyz", true, NULL) == NIL8 && trie_lookup(&tr, "x", true, NULL) == NIL8);
      trie_t t2; trie_init(&t2); for (uint8_t i = 0; i < 9; i++) (void)trie_add(&t2, w[i], i); (void)trie_add(&t2, "scan", 9);
      assert(trie_lookup(&t2, "sa", true, NULL) == 4 && trie_lookup(&t2, "sc", true, NULL) == 9); }   /* Check yourself 2 */
    puts("ch10 tests: all passed");
    return 0;
}
