# P11.02 (E) — Build the tree from a histogram in O(n)

Chapter 11, §11.2. Level: **Easy**.

**The situation.** After a restart, the gateway reads the 64 bin counts of the field from its last save. Adding them one by one with `fen_add` takes 64 updates of up to 7 steps each; the gateway wants the tree in one pass.

**Your task.** Complete `fen_build(t, count)`: fill `t[1..64]` of a Fenwick tree (as in §11.2: `t[j]` is the sum of the `lowbit(j)` counts that end at bin `j - 1`; `t[0]` is not used) from `count[0..63]`, in O(64): every `t[j]` is written a fixed number of times, not once per set bit.

**Example.** `count` = {0, 3, 5, 2, 0, 1, 0, 1, then 56 zeros} → `t[1..8]` = {0, 3, 5, 10, 0, 1, 0, 12}, and `t[16]`, `t[32]`, `t[64]` = 12.

**Hint.** copy the counts into `t[j]` (bin `j - 1`), then for `j` = 1 to 64 add `t[j]` to its parent `t[j + lowbit(j)]`, if that parent exists. Each block then holds its own count plus the blocks just below it.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P11.02_fenwick_build.c`. Try the problem first.
