# P10.02 (M) — The nodes in an ID range

Chapter 10, §10.2. Level: **Medium**.

**The situation.** The command `list 3A00 3AFF` prints only the nodes of one production batch. The tree has up to 255 nodes; the walk should not visit the subtrees that cannot hold an ID of the range.

**Your task.** Complete `ids_in_range`: write the IDs `x` with `a <= x <= b` to `out`, in increasing order (at most `cap`), and return how many there are. Count every node you visit in `*visited`. Your walk may visit at most the IDs of the range plus two paths from the root (2 × the height). No recursion.

**Example.** IDs 50, 30, 70, 20, 40, 80, 45 (in that order), range 35 … 60 → 40, 45, 50.

**Hint.** go left only when the node's ID is larger than `a`, and right only when it is smaller than `b` (§10.2); the walk of §10.3 with an explicit stack gives the order.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P10.02_id_range.c`. Try the problem first.
