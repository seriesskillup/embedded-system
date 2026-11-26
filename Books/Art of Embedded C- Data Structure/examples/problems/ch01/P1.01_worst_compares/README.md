# P1.01 (E) — The worst case of a search, before you run it

Chapter 1, §1.2. Level: **Easy**.

**The situation.** The node table may grow from 16 nodes to a few thousand in a larger field. Before choosing the search, the designer wants the worst number of comparisons of each one, as a formula, for any size `n`.

**Your task.** Complete `worst_linear(n)` and `worst_binary(n)`: the most comparisons a linear search and the lower-bound binary search of §1.2 make on `n` sorted entries (`n` up to 2³²−1). The binary search halves the range `[lo, hi)` at each comparison.

**Example.** `n = 16`: linear 16, binary 5. `n = 1`: 1 and 1. `n = 0`: 0 and 0.

**Hint.** the binary search makes ⌊log₂ n⌋ + 1 comparisons at most: count how often you can halve `n` (rounding up) until it is 0 (§1.2).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P1.01_worst_compares.c`. Try the problem first.
