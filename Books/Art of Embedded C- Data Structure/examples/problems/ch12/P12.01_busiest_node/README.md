# P12.01 (E) — The busiest node of the mesh

Chapter 12, §12.2. Level: **Easy**.

**The situation.** The gateway keeps the mesh as a bit matrix: bit `j` of `row[i]` is set when vertices `i` and `j` have a link (both ways). The node with the most links relays the most traffic and runs out of battery first; the technician wants it on the service screen.

**Your task.** Complete `busiest(row, n, &links)`: return the vertex with the most links (the lowest number on a tie) and set `links` to its count. `n` ≤ 32.

**Example.** Links 0–1, 0–2, 1–2, 2–3: vertex 2 with 3 links.

**Hint.** the number of links of `i` is the number of set bits of `row[i]`; count them with a loop over the lowest set bit, or the SWAR popcount of Chapter 2 (§12.2).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P12.01_busiest_node.c`. Try the problem first.
