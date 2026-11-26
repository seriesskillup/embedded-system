# P12.04 (M) — The links that close a loop

Chapter 12, §12.3. Level: **Medium**.

**The situation.** A link that joins two vertices already in one group closes a **loop**: it is a second path between them. Loops are good for robustness and bad for flooding, where every loop sends copies around again. The planner wants, from the log of confirmed links (in order), the links that closed a loop at the moment they came.

**Your task.** Complete `loop_links(n, a, b, m, out)`: write into `out` the indices `k` of the links `a[k]`–`b[k]` that join two vertices that are already in one group, in order, and return how many. A link from a vertex to itself counts as a loop. `n` ≤ 32.

**Example.** `n = 3`, links 0–1, 1–2, 0–2, 0–1: links 2 and 3 close loops: out = {2, 3}, return 2.

**Hint.** the union of union-find returns false when the two vertices have the same root: that is exactly a loop (§12.3). The links that are not loops form a spanning forest.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P12.04_loop_links.c`. Try the problem first.
