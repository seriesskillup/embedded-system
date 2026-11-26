# P8.12 (E) — Two nodes in one home slot

Chapter 8, §8.5. Level: **Easy**.

**The situation.** The node table of §8.4 has 32 slots for 16 nodes. A designer hopes that a good hash gives every node its own home slot, so that no lookup ever needs a second probe.

**Your task.** Complete `p_shared(n, m)`: the exact probability that at least two of `n` keys get the same home slot in a table of `m` slots, if the hash behaves like a random function (§8.5). Then complete `n_for_half(m)`: the smallest `n` for which that probability is at least 0.5.

**Example.** `p_shared(16, 32)` ≈ 0.990; `p_shared(2, 32)` = 1/32; `n_for_half(32)` = 7; `n_for_half(365)` = 23.

**Hint.** the product of §8.5: all home slots different has the probability (m − 0)/m × (m − 1)/m × … × (m − n + 1)/m.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P8.12_shared_home.c`. Try the problem first.
