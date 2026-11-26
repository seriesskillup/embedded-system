# P6.02 (M) — Undo the dry limits, and know the lowest one

Chapter 6, §6.2. Level: **Medium**.

**The situation.** The gateway keeps the last 16 changes of a node's dry limit (a raw moisture value) so that the technician can type `undo`. The irrigation check needs the **lowest** limit that is still in the undo history, at any time, in O(1) time: it runs after every packet.

**Your task.** Complete `sp_push`, `sp_pop` and `sp_min` for the struct `sp_hist_t` (two stacks of 16 entries). `sp_push` returns `false` when the history is full; `sp_pop` returns `false` when it is empty; `sp_min` returns `INT16_MAX` when it is empty. Limits are raw moisture values.

**Example.** push 210, push 180, push 195 → min 180; pop → min 180; pop → min 210.

**Hint.** The second stack holds, at each level, the minimum of everything below and at that level.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P6.02_setpoint_undo.c`. Try the problem first.
