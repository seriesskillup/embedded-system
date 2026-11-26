# P3.05 (M) — The busiest ten minutes

Chapter 3, §3.3. Level: **Medium**.

**The situation.** The gateway keeps the number of packets of each minute of the day. The report must name the ten minutes with the most traffic.

**Your task.** Complete `busiest_window`. Return the start of the first window of `w` readings (1 ≤ `w` ≤ `n`) with the largest sum. The time must be O(n), not O(n · w).

**Example.** `{1, 3, 2, 6, 1, 1}`, `w = 2` → 2 (2 + 6 = 8).

**Hint.** Prefix sums give each window in one subtraction (§3.3). A running window sum also works: add the new reading, subtract the one that leaves.

```c
size_t busiest_window(const uint16_t *x, size_t n, size_t w);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P3.05_busiest_window.c`. Try the problem first.
