# P11.04 (H) — The first minute below a level

Chapter 11, §11.3. Level: **Hard**.

**The situation.** When the irrigation alarm comes, the agronomist asks when the field first fell below the alarm level: the first minute, from a given minute on, whose driest reading is below a level.

**Your task.** Complete `first_below(s, l, x)`: the smallest index `i >= l` whose value in the segment tree `s` (the `segmin_t` of §11.3, 64 leaves) is below `x`, or 64 if there is none. It must take O(log 64) steps: no walk over the leaves one by one.

**Example.** values 1310, 1220, 1405, 1180, 1530 at 0 to 4, the rest 0xFFFF → `first_below(s, 0, 1300)` = 1; `first_below(s, 2, 1300)` = 3; `first_below(s, 4, 1300)` = 64.

**Hint.** two phases. Go up from the leaf `l` as in `seg_min`, taking the blocks that start at `l` or after it, left to right, until one has a minimum below `x`. Then go down inside that block: at each entry, take the left child if its minimum is below `x`, else the right child.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P11.04_first_below.c`. Try the problem first.
