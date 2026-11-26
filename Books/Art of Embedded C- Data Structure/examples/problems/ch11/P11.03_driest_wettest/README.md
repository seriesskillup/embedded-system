# P11.03 (M) — The driest and the wettest at once

Chapter 11, §11.3. Level: **Medium**.

**The situation.** The agronomist wants, for any range of the last 64 minutes, both the driest and the wettest reading: the spread shows whether the field dries evenly.

**Your task.** Complete the three functions of `mm_t`, a bottom-up segment tree of 64 leaves that keeps a pair (minimum, maximum) in every entry: `mm_init` (every leaf "no value": minimum `0xFFFF`, maximum 0), `mm_set(m, i, v)` (value `i` becomes `v`, O(log 64)), and `mm_range(m, l, r, &lo, &hi)` for the values `[l, r)`, `r > l` (O(log 64)). A range with no value returns `lo = 0xFFFF`, `hi = 0`.

**Example.** values 1310, 1220, 1405, 1180, 1530 at 0 to 4 → `mm_range(m, 1, 4)`: 1180 and 1405; `mm_range(m, 0, 5)`: 1180 and 1530.

**Hint.** the segment tree of §11.3, with two numbers per entry: a parent keeps the smaller minimum and the larger maximum of its children; the query takes the same entries as `seg_min` and combines both numbers.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P11.03_driest_wettest.c`. Try the problem first.
