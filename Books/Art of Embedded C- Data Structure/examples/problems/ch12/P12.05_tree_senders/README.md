# P12.05 (E) — Who forwards the broadcast?

Chapter 12, §12.4. Level: **Easy**.

**The situation.** The gateway sends new settings down its broadcast tree: each vertex that has at least one child in the tree forwards the message once; a leaf only listens. The tree is given by `parent[v]`, the vertex above `v`; the root (the gateway) and the vertices not in the tree have `0xFF`. The planner wants the senders and the depth: the number of forwards, and the hops to the farthest vertex.

**Your task.** Complete `senders(parent, n, &deepest)`: return the set of vertices that have a child (bit `v` set), and set `deepest` to the largest number of hops from a vertex up to the root. `n` ≤ 32.

**Example.** `parent = {16, 0, 0, 2, …, 16: 0xFF}`: the senders are 16, 0, 2; the deepest is vertex 3, 3 hops.

**Hint.** a vertex is a sender if it is the parent of some vertex: one pass sets bit `parent[v]`. For the depth, climb from each vertex (§12.4).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P12.05_tree_senders.c`. Try the problem first.
