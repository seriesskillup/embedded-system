# P2.10 (M) — Every group of the nodes a relay can reach

Chapter 2, §2.5. Level: **Medium**.

**The situation.** A relay node can reach some of the gateway's 16 nodes: the set `reach`, one word. The planner tries every group of these nodes (every subset of `reach`) to choose which ones the relay serves. Counting from 0 to 2¹⁶ − 1 and skipping the numbers that are not inside `reach` wastes most of the passes when `reach` is small.

**Your task.** Complete `sub_subsets(reach, out)`: write every subset of `reach` into `out`, from `reach` itself down to the empty set, and return how many there are (2 to the power of popcount(reach)). Use no loop over all 2¹⁶ numbers.

**Example.** `reach = 0b1010` → `1010, 1000, 0010, 0000` (4 subsets).

**Hint.** `sub = (sub − 1) & reach` gives the next smaller subset: subtracting 1 borrows through the low bits, and `& reach` keeps only bits of `reach`. Stop after the empty set (§2.5).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P2.10_sub_subsets.c`. Try the problem first.
