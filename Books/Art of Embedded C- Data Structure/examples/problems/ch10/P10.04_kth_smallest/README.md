# P10.04 (M) — The k-th smallest ID

Chapter 10, §10.3. Level: **Medium**.

**The situation.** The console pages through the node list: `list` shows 8 nodes at a time, so it needs the k-th smallest ID without building the whole sorted list in RAM.

**Your task.** Complete `kth_smallest`: write the k-th smallest ID of the tree (k = 1 is the smallest) to `*out` and return true; return false if the tree has fewer than k nodes or k = 0. No recursion; stop as soon as you have it.

**Example.** IDs 50, 30, 70, 20, 40, 80, 45 → k = 1: 20; k = 4: 45; k = 7: 80; k = 8: false.

**Hint.** the in-order walk of §10.3 with an explicit stack visits the IDs in increasing order: stop at its k-th visit.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P10.04_kth_smallest.c`. Try the problem first.
