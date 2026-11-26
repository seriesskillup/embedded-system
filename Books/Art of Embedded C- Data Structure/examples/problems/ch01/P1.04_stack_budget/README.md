# P1.04 (M) — The stack budget from the call graph

Chapter 1, §1.3. Level: **Medium**.

**The situation.** The compiler writes the frame size of every function (`-fstack-usage`), and a tool writes who calls whom. The firmware has no recursion and no calls through pointers, so the call graph has no cycle. The deepest stack is the largest sum of frames along a path of calls from `main`, plus the frame of the deepest interrupt (which can come at the deepest moment).

**Your task.** Complete `worst_stack(frame, n, from, to, m, irq)`: functions `0 … n−1` (0 is `main`) with their frame sizes, `m` calls `from[k] → to[k]`; return the largest sum of frames along a call path that starts at `main`, plus `irq`. `n` ≤ 64.

**Example.** main 32 → a 16 → c 40, main → b 100: worst 132 (main, b); plus irq 64: 196.

**Hint.** the deepest path from each function is its frame plus the deepest of its callees; compute it with memoization (each function once), with no recursion: process the functions in an order where every callee comes before its callers (§1.3, and the order of Chapter 12).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P1.04_stack_budget.c`. Try the problem first.
