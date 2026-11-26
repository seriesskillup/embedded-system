# P7.03 (M) — Find where a corrupted timer list loops

Chapter 7, §7.2. Level: **Medium**.

**The situation.** A health check of the gateway runs once per minute. It checks the list of pending timers (§7.2): if a bug has linked a timer back to an earlier one, the scheduler would loop forever and the watchdog would reset the board. The check must find the **first timer of the loop**, so that the log can name it, with O(1) extra memory (no "visited" flags).

**Your task.** Complete `loop_start`. Return the first node that is reached twice when you follow the links from `head`, or `NULL` if the list ends.

**Example.** `1 → 2 → 3 → 4 → 5 → (back to 3)` → the node with key 3.

**Hint.** Fast and slow pointers meet inside the loop (§7.2). Then start one pointer again at `head` and move both by one step: they meet at the start of the loop. Compare nodes, not keys.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P7.03_loop_start.c`. Try the problem first.
