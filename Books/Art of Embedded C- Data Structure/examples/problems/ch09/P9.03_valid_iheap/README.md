# P9.03 (E) — Is the position table right?

Chapter 9, §9.3. Level: **Easy**.

**The situation.** A bug in a heap with a position table is silent: the heap still pops in order for a while, until a cancel moves the wrong timer. The gateway's self-test checks the timer heap after every change in a debug build.

**Your task.** Complete `iheap_valid(q)`: return true when (1) every parent is earlier than or equal to its children (wrap-safe), (2) `pos[a[i].id] == i` for every item, (3) every id that is not in the array has `pos[id] == 0xFF`, and no id appears twice.

**Example.** deadlines {5, 9, 12} with ids {4, 0, 7} and `pos[4] = 0, pos[0] = 1, pos[7] = 2`, all others 0xFF → true; the same with `pos[0] = 2` → false.

**Hint.** check the three rules one by one; for rule 3, count how many items point to each id, or check that `pos[id]` is either 0xFF or an index whose item has that id (§9.3).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P9.03_valid_iheap.c`. Try the problem first.
