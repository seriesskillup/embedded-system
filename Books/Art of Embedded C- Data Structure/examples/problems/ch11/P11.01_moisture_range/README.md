# P11.01 (M) — The nodes with moisture in a range

Chapter 11, §11.2. Level: **Medium**.

**The situation.** Besides the median, the agronomist asks: how many soil nodes are now between two moisture levels? The answer must be up to date after every packet.

**Your task.** Complete the four functions of `mr_t`: 16 soil nodes, 64 moisture bins. `mr_set(m, node, bin)` puts the node in that bin (taking it out of its old bin, if it had one); `mr_forget(m, node)` takes it out; `mr_count(m, a, b)` returns how many nodes are in the bins `[a, b)` (0 ≤ a ≤ b ≤ 64). Each call must take O(log 64) steps, not a walk over the bins or the nodes.

**Example.** nodes 0, 1, 2 in bins 10, 20, 30 → `mr_count(m, 15, 31)` = 2; after `mr_set(m, 2, 5)`, it is 1.

**Hint.** a Fenwick tree of the counts per bin (§11.2): a count of a range is the difference of two running totals, and moving a node is `-1` in its old bin and `+1` in the new one.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P11.01_moisture_range.c`. Try the problem first.
