# P3.06 (M) — Dry patches on an 8 × 8 grid of plots

Chapter 3, §3.3. Level: **Medium**.

**The situation.** The field is a grid of 8 × 8 plots, one moisture reading each. The planner checks many rectangles of plots per hour for a dry patch.

**Your task.** Complete `heat_build` (2-D prefix sums, once per frame) and `heat_sum` (the sum of the rows `[r0, r1)` and columns `[c0, c1)`, in O(1)).

**Example.** All pixels 1: `heat_sum(pre, 2, 3, 5, 7)` = 3 × 4 = 12.

**Hint.** `pre[r][c]` = sum of the rectangle `[0, r) × [0, c)`. Build: `pre[r+1][c+1] = px[r][c] + pre[r][c+1] + pre[r+1][c] − pre[r][c]`. Query: four corners, as in §3.3 but in two directions.

```c
void     heat_build(const uint16_t px[8][8], uint32_t pre[9][9]);
uint32_t heat_sum(const uint32_t pre[9][9], int r0, int c0, int r1, int c1);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P3.06_heat_map.c`. Try the problem first.
