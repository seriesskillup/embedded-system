# P12.06 (M) — The cheapest route to the gateway

Chapter 12, §12.4. Level: **Medium**.

**The situation.** The tree of least cost of §12.4 makes the whole broadcast cheap, but not each route: a node deep in that tree may reach the gateway more cheaply another way. For the data that each node sends **up** to the gateway, the planner wants each node's cheapest route: the one with the smallest sum of link costs (1 good, 2 fair, 4 poor; 0 = no link).

**Your task.** Complete `routes(cost, n, src, dist, prev)`: `cost[i][j]` is the cost of the link (symmetric, 0 = none), `n` ≤ 17; fill `dist[v]` with the cheapest cost from `src` to `v` (0xFFFF if unreachable) and `prev[v]` with the vertex before `v` on that route (0xFF for `src` and the unreachable).

**Example.** A square 0–1–3–2–0 with costs 1, 4, 1, 1 and `src = 0`: `dist[3] = 2` through 2, not 5 through 1.

**Hint.** Dijkstra's algorithm with an array: `n` times, take the unfinished vertex with the smallest `dist` (a scan of 17), finish it, and lower the `dist` of its neighbours. O(n²), no heap needed at this size (§12.4).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P12.06_cheapest_route.c`. Try the problem first.
