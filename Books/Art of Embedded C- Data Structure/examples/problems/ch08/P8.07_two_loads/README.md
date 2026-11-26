# P8.07 (M) — Two loads for one spare output

Chapter 8, §8.4. Level: **Medium**.

**The situation.** A power controller has one spare output that can give exactly `budget` mA. It has a list of the currents of the loads that are still off (in mA). It wants two loads that use the whole budget.

**Your task.** Complete `two_loads`. Find `i < j` with `ma[i] + ma[j] == budget`; return true and set `*i`, `*j` (the first `j` in the list that completes a pair, and the earliest `i` for it). `n` ≤ 256.

**Example.** {300, 120, 450, 80, 200}: budget 500 → i = 0, j = 4 (300 + 200); budget 530 → i = 2, j = 3 (450 + 80); budget 1 000 → false.

**Hint.** one pass; for each `ma[j]`, look up `budget − ma[j]` in a table of the values seen so far (open addressing, 512 slots, §8.4), then insert `ma[j]` if it is new. O(n) instead of O(n²).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P8.07_two_loads.c`. Try the problem first.
