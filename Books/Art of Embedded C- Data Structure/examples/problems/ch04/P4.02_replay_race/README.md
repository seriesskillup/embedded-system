# P4.02 (M) — Replay a race on the packet counter

Chapter 4, §4.2. Level: **Medium**.

**The situation.** A bug report says the gateway lost packet counts. A trace from the debugger shows the exact order of the instructions of the main loop (`M`) and the interrupt (`I`) on the shared counter. Each context does `count++` as three steps: **load** the counter into its register, **add** 1 to its register, **store** its register. Each context has its own register; an interrupt cannot be cut by the main loop.

**Your task.** Complete `replay(start, steps, n, &lost)`: run the `n` steps on a counter that starts at `start`, return its final value, and set `lost` to the number of increments that are missing from it (each completed store was one increment).

**Example.** `start = 10`, steps `M:load, I:load, I:add, I:store, M:add, M:store` → 11, `lost = 1`: the main loop stored 11 over the interrupt's 11.

**Hint.** two registers, `reg[M]` and `reg[I]`; count the stores; lost = stores − (final − start) (§4.2).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P4.02_replay_race.c`. Try the problem first.
