# P2.06 (E) — The missing reading number

Chapter 2, §2.3. Level: **Easy**.

**The situation.** A node sends a stored block of readings numbered 0 … n, after an outage, in any order. One reading is missing, so `n` numbers arrive.

**Your task.** Write `uint32_t missing_seq(const uint32_t *seq, uint32_t n)` that returns the missing number. Do not add up the numbers.

**Example.** `{3, 0, 1}` (n = 3) → 2.

**Hint.** XOR all numbers `0 … n` and all received numbers: `x ^ x = 0`, so each number that arrived cancels (§2.1.2). A set of `n + 1` bits (§2.3) also works, with more RAM. Why does the sum formula `n(n + 1)/2` risk overflow for a large `n`?

```c
uint32_t missing_seq(const uint32_t *seq, uint32_t n);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P2.06_missing_seq.c`. Try the problem first.
