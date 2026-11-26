# P12.02 (M) — Count the triangles of the mesh

Chapter 12, §12.2. Level: **Medium**.

**The situation.** A **triangle** is three vertices that all link to each other. Triangles make a mesh robust: if one link of a triangle fails, the two vertices still reach each other through the third. The planner wants the number of triangles of the mesh as one figure of its health.

**Your task.** Complete `triangles(row, n)`: the number of triangles in the bit matrix of `n` ≤ 32 vertices, each counted once. Do better than three nested loops over all vertices.

**Example.** Links 0–1, 0–2, 1–2, 2–3, 1–3: two triangles (0 1 2 and 1 2 3).

**Hint.** for each link `a`–`b` with `a < b`, the third vertices are the common neighbours above `b`: `row[a] & row[b]` masked to the bits above `b`, then a popcount (§12.2).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P12.02_mesh_triangles.c`. Try the problem first.
