# P8.03 (E) — The first packet type seen only once

Chapter 8, §8.2. Level: **Easy**.

**The situation.** The gateway logs the type byte of every packet of one minute. A packet type that appears only once may come from a node with a new firmware, so the service report shows the first such packet.

**Your task.** Complete `first_single`. Return the index in `t[0..n)` of the first type byte that appears exactly once in the whole log, or -1 if there is none.

**Example.** {'D', 'H', 'D', 'X', 'H', 'Y'} → 3 (`'X'`: `'D'` and `'H'` appear twice).

**Hint.** two passes with a direct-address table of 256 counters (§8.2): count, then find the first type whose count is 1.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P8.03_first_single_type.c`. Try the problem first.
