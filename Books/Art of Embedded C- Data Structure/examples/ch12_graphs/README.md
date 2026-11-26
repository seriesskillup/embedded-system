# Chapter 12 — Graphs in a Small Memory

| File / folder | Context | What it shows |
|---|---|---|
| `graphs.h`, `graphs.c` | host-test, target | §12.1.2 a walk from the gateway with a queue of 17 (hops, the next vertex toward it); §12.2 the mesh as a bit matrix of 17 rows: reports, links that both ends confirm, the cost of a link; §12.3 union-find (union by size, path halving) and the groups of the mesh; §12.4 the broadcast tree of least cost (Kruskal), rooted at the gateway; the senders of a tree |
| `test_graphs.c` | host-test | 3 000 random meshes: hops against Floyd-Warshall, groups against paths, the tree's cost against Prim, every vertex climbs to the gateway |
| `contrast.h`, `contrast.c`, `test_contrast.c` | host-test | the sample field of the book (Figure 12.2) and a barrier across it; a byte matrix, compressed rows (CSR), a walk over 32-bit IDs with a list or the hash set of Chapter 8, groups by walks, union-find with no balance, flooding; prints the numbers of the design-choice tables |
| `hashcrc.*`, `crc16_table.c` | copies | the node table's hash set, from `examples/ch08_hash` |
| `lab/` | target | the three labs of the chapter (Lab Manual, Chapter 12) |
| `project_mesh/` | host and target | the chapter project: the gateway's mesh table (§12.8.3) |

The practice problems are in `../problems/ch12/`.

## Build and run

```
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_graphs.c graphs.c -o t && ./t
gcc -std=c17 -Wall -Wextra test_contrast.c contrast.c graphs.c hashcrc.c crc16_table.c -o tc && ./tc
arm-none-eabi-gcc -std=c17 -mcpu=cortex-m0plus -mthumb -Os -fstack-usage -c graphs.c
```

`./tc` prints the numbers of the book:

```
12.2 the field: 60 links, 1 one-way report
12.2 RAM: link bit matrix 68 B (with the reports 272 B), byte matrix 289 B, CSR 258 B for 120 entries
12.2 degree of node 5: bits 1 popcount = 10; bytes 17 reads = 10
12.2 common neighbours of 5 and 10: bits 1 AND + popcount = 6; bytes 17 reads = 6; CSR 12 steps = 6
12.2.1 walk over 32-bit IDs, 60 links: list of seen IDs 17 reached, 1068 compares; hash set 17 reached, 209 probes
12.3 groups of the field: walk 1, union-find 1
12.3 16 unions along a chain: no balance: deepest 16, find(0) 16 steps; union by size: deepest 1
12.3 union by size, equal groups joined pairwise: deepest 4 (log2 16)
12.3 a barrier between columns 1 and 2: 2 groups; the gateway reaches 9 vertices; cut off: 2 3 6 7 10 11 14 15
12.4 flooding: 17 sends, 120 receptions
12.4 tree of fewest hops: 9 senders, link cost 53, deepest 4 hops
12.4 tree of least cost:  13 senders, link cost 16, deepest 7 hops
```

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Function | Flash | Stack |
|---|---|---|
| `mesh_links` (17 rows, one pass per reported link) | 94 B | 40 B |
| `mesh_bfs` (a queue of 17 bytes) | 128 B | 64 B |
| `uf_find` / `uf_union` / `mesh_groups` | 20 B / 72 B / 76 B | 0 / 16 B / 32 B |
| `mesh_mst` (insertion sort of the links, union-find, a walk to root the tree) | 336 B | 184 B, plus the caller's 408-byte list of links |
| `low_index`, `pop32` | 24 B + 32 B table, 52 B | 0 |

RAM: the links of the mesh are 68 bytes (17 rows of 32 bits); with the reports and their ratings, 272 bytes; union-find 35 bytes.
