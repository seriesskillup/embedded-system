# P6.04 (M) — The worst sustained water deficit

Chapter 6, §6.3. Level: **Medium**.

**The situation.** Once an hour the gateway computes the field's **water deficit**: how far the driest 10 % are below the dry limit (0 when they are not). Irrigation is planned on the **worst sustained deficit**: for any run of consecutive hours, the smallest deficit in the run times the number of hours, and the largest such product over all runs. A long, steady deficit can be worse than one sharp hour.

**Your task.** Complete `worst_deficit(d, n, stack)`: return the largest `min(d[a..b]) × (b − a + 1)` over all runs of `d[0..n−1]` (`n` up to 1 024), in O(n), using the caller's array `stack` of `n` entries.

**Example.** `{2, 1, 5, 6, 2, 3}` → 10 (hours 2–3: min 5 × 2 hours); `{3, 3, 3}` → 9; `{}` → 0.

**Hint.** a monotonic stack of hour indices whose deficits **rise** upward (§6.3). When a smaller deficit comes, each popped hour `j` has found the first smaller hour to its right (the current one); the first smaller hour to its left is the new top of the stack. Its run spans between them. Push a sentinel 0 after the last hour to empty the stack.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P6.04_worst_deficit.c`. Try the problem first.
