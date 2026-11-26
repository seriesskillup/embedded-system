/* Chapter 10 — shows where each weak version fails, with numbers for the book.
 * gcc -std=c17 -Wall -Wextra -O2 test_contrast.c contrast.c bst.c -o c && ./c
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contrast.h"

static uint32_t rng = 99u;
static uint32_t rnd(void) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; }

int main(void)
{
    /* 1. BST shape: sorted inserts vs random inserts vs balanced build, 255 keys */
    tkey_t keys[255]; for (int i = 0; i < 255; i++) keys[i] = (tkey_t)i;
    tree_t ts; tree_init(&ts); for (int i = 0; i < 255; i++) bst_insert(&ts, keys[i]);
    double hsum = 0, lsum = 0; int hmax = 0, lmax = 0;
    for (int r = 0; r < 1000; r++) {
        tkey_t p[255]; memcpy(p, keys, sizeof p);
        for (int i = 254; i > 0; i--) { int j = (int)(rnd() % (uint32_t)(i + 1)); tkey_t x = p[i]; p[i] = p[j]; p[j] = x; }
        tree_t tr; tree_init(&tr); for (int i = 0; i < 255; i++) bst_insert(&tr, p[i]);
        int h = tree_height(&tr); hsum += h; if (h > hmax) hmax = h;
        uint8_t ls; bst_find(&tr, 254, &ls); lsum += ls; if (ls > lmax) lmax = ls;   /* the largest key */
    }
    printf("random inserts: find the largest key (254) in %.1f steps on average, %d worst\n", lsum / 1000.0, lmax);
    tree_t tb; bst_build_balanced(&tb, keys, 255);
    uint8_t st; bst_find(&ts, 254, &st); uint8_t sb; bst_find(&tb, 254, &sb);
    printf("255 keys: sorted inserts height %u (find 254: %u steps); random inserts height %.1f average, %d worst of 1000; balanced build height %u (find 254: %u steps)\n",
           tree_height(&ts), st, hsum / 1000, hmax, tree_height(&tb), sb);

    /* 2. recursion depth of an in-order walk on the degenerate tree */
    tkey_t out[255]; uint32_t md = 0; size_t k = inorder_rec(&ts, ts.root, out, 0, 1, &md);
    printf("recursive in-order walk of the sorted-insert tree: %zu keys, recursion depth %u\n", k, md);

    /* 3. command lookup: 16 commands */
    const char *names[16] = { "adc", "baud", "clear", "dump", "echo", "flash", "gpio", "help", "i2c", "led", "log", "reset", "spi", "stat", "temp", "time" };
    trie_t tr; trie_init(&tr); for (uint8_t i = 0; i < 16; i++) assert(trie_add(&tr, names[i], i));
    uint32_t cl = 0, ct = 0, cl_miss = 0, ct_miss = 0;
    for (int i = 0; i < 16; i++) { assert(cmd_lookup_linear(names, 16, names[i], &cl) == i); assert(trie_lookup(&tr, names[i], false, &ct) == i); }
    (void)cmd_lookup_linear(names, 16, "tiem", &cl_miss); (void)trie_lookup(&tr, "tiem", false, &ct_miss);
    printf("16 commands: linear strcmp %.1f char compares per lookup (miss 'tiem': %u); trie %.1f (miss: %u); trie nodes used %u\n",
           cl / 16.0, cl_miss, ct / 16.0, ct_miss, tr.used);

    /* 3b. 100 random 4..6 letter commands (the trie needs a larger pool: count nodes only) */
    { static char words[100][8]; const char *ptr[100];
      for (int i = 0; i < 100; i++) { int L = 4 + (int)(rnd() % 3u); for (int j = 0; j < L; j++) words[i][j] = (char)('a' + rnd() % 26u); words[i][L] = 0; ptr[i] = words[i]; }
      uint32_t c = 0; for (int i = 0; i < 100; i++) (void)cmd_lookup_linear(ptr, 100, ptr[i], &c);
      /* trie cost: at each level, scan the siblings; count with a trie built in a big local pool */
      static struct { char ch; int child, sib; } n[2000]; int used = 1; n[0].child = n[0].sib = -1;
      for (int i = 0; i < 100; i++) { int node = 0; for (const char *q = ptr[i]; *q; q++) { int *lk = &n[node].child; while (*lk >= 0 && n[*lk].ch != *q) lk = &n[*lk].sib;
          if (*lk < 0) { n[used].ch = *q; n[used].child = n[used].sib = -1; *lk = used++; } node = *lk; } }
      uint32_t tc = 0; for (int i = 0; i < 100; i++) { int node = 0; for (const char *q = ptr[i]; *q; q++) { int k2 = n[node].child; while (k2 >= 0) { tc++; if (n[k2].ch == *q) break; k2 = n[k2].sib; } node = k2; } }
      printf("100 random commands: linear strcmp %.1f char compares per lookup; trie %.1f; trie nodes %d\n", c / 100.0, tc / 100.0, used); }

    /* 4. the gateway's 16 soil nodes: sorted, 10 000 random orders, balanced (§10.2) */
    { rng = 16u; tkey_t k16[16]; for (int i = 0; i < 16; i++) k16[i] = 0x2F31A000u + 16u * (tkey_t)i;
      tree_t t; tree_init(&t); for (int i = 0; i < 16; i++) bst_insert(&t, k16[i]); uint8_t hs = tree_height(&t);
      double sum = 0; int worst = 0;
      for (int r = 0; r < 10000; r++) { tkey_t p[16]; memcpy(p, k16, sizeof p);
          for (int i = 15; i > 0; i--) { int j = (int)(rnd() % (uint32_t)(i + 1)); tkey_t x = p[i]; p[i] = p[j]; p[j] = x; }
          tree_init(&t); for (int i = 0; i < 16; i++) bst_insert(&t, p[i]); int h = tree_height(&t); sum += h; if (h > worst) worst = h; }
      bst_build_balanced(&t, k16, 16);
      printf("16 keys: sorted inserts height %u; random inserts height %.1f average, %d worst of 10000; balanced build height %u\n",
             hs, sum / 10000, worst, tree_height(&t)); }

    puts("ch10 contrast tests: all passed");
    return 0;
}
