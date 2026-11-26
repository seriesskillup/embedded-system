# Chapter 10 — Search Trees and Tries

| File / folder | Context | What it shows |
|---|---|---|
| `bst.h`, `bst.c` | host-test, target | §10.2 a binary search tree of node IDs in a pool of 8-byte records, linked by 1-byte indices (insert, find, delete, the next larger key, the balanced build with an explicit stack of ranges); §10.3 the in-order walk with an explicit stack, the level walk with a queue (height, right view); §10.4 a trie of command words with first-child / next-sibling links, and the lookup with unique short forms |
| `test_bst.c` | host-test | the tree against a sorted list (random inserts and deletes, 1 000 trials); the examples of Figure 10.2 and Tables 10.5, 10.6; the trie of the console's nine commands (Figure 10.4, Table 10.10) |
| `contrast.h`, `contrast.c`, `test_contrast.c` | host-test | the recursive walk and the list of names with `strcmp`; prints the numbers of the design-choice tables |
| `lab/` | target | the three labs of the chapter (Lab Manual, Chapter 10) |
| `project_console/` | host and target | the chapter project: the node list and the service console (§12.8.1) |

The practice problems are in `../problems/ch10/`.

## Build and run

```
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_bst.c bst.c -o t && ./t
gcc -std=c17 -O2 -Wall -Wextra test_contrast.c contrast.c bst.c -o tc && ./tc
arm-none-eabi-gcc -std=c17 -mcpu=cortex-m0plus -mthumb -Os -fstack-usage -c bst.c
```

`./tc` prints the numbers of the book:

```
random inserts: find the largest key (254) in 6.2 steps on average, 14 worst
255 keys: sorted inserts height 255 (find 254: 255 steps); random inserts height 16.9 average, 24 worst of 1000; balanced build height 8 (find 254: 8 steps)
recursive in-order walk of the sorted-insert tree: 255 keys, recursion depth 255
16 commands: linear strcmp 12.6 char compares per lookup (miss 'tiem': 19); trie 10.9 (miss: 16); trie nodes used 60
100 random commands: linear strcmp 57.7 char compares per lookup; trie 17.6; trie nodes 424
16 keys: sorted inserts height 16; random inserts height 7.0 average, 13 worst of 10000; balanced build height 5
```

## Measured (GCC 13.2, `-Os`, XIAO SAMD21 / Cortex-M0+)

| Function | Flash | Stack |
|---|---|---|
| `bst_insert` / `bst_find` / `bst_delete` / `bst_next` | 96 B / 62 B / 124 B / 66 B | 12 B / 12 B / 16 B / 32 B |
| `bst_build_balanced` | 192 B | 168 B (the stack of 16 ranges) |
| `tree_inorder` / `tree_height` / `tree_right_view` | 70 B / 100 B / 132 B | 280 B / 280 B / 296 B (a stack or queue of 255 entries) |
| `trie_add` / `trie_lookup_nodes` | 98 B / 100 B | 32 B / 20 B |
| `inorder_rec` (contrast) | 64 B | **40 B per level** |

RAM: a tree node 8 bytes (16 nodes: 128 bytes + 3); a trie node 4 bytes (the console's nine commands: 32 nodes, 128 bytes, `const` in flash in the project). With `TPOOL` set to 16 (`bst_cfg.h`), the walks need 16-entry stacks and queues instead of 255.
