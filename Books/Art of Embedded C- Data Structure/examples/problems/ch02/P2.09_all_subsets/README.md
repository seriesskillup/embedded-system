# P2.09 (M) — Every combination of test options

Chapter 2, §2.5. Level: **Medium**.

**The situation.** A bench test has `n` on/off options (n ≤ 8). The test must run once with every combination of options.

**Your task.** Write `int all_subsets(int n, uint8_t out[256])` that writes every combination as a bit pattern (bit k = option k on) into `out`, and returns how many there are.

**Example.** `n = 2` → 4 combinations: `00`, `01`, `10`, `11`.

**Hint.** A counter from 0 to 2ⁿ − 1 (§2.5.3).

```c
int all_subsets(int n, uint8_t out[256]);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P2.09_all_subsets.c`. Try the problem first.
