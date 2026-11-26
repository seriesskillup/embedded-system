# P2.08 (M) — Fewest bit changes to reach a configuration

Chapter 2, §2.4. Level: **Medium**.

**The situation.** Two enable registers `a` and `b` are OR-ed by the hardware into the final configuration. The target configuration is `c`.

**Your task.** Write `int min_flips(uint32_t a, uint32_t b, uint32_t c)` that returns the fewest single-bit changes in `a` and `b` so that `(a | b) == c`.

**Example.** `a = 2` (`010`), `b = 6` (`110`), `c = 5` (`101`) → 3.

**Hint.** Look at one bit position at a time. If `c` has a 1, one change is enough when both are 0. If `c` has a 0, every 1 in `a` or `b` must change: when both are 1, that is two changes.

```c
int min_flips(uint32_t a, uint32_t b, uint32_t c);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P2.08_min_flips.c`. Try the problem first.
