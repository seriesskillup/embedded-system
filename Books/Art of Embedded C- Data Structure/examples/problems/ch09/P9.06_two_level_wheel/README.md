# P9.06 (H) — A wheel of wheels

Chapter 9, §9.4. Level: **Hard**.

**The situation.** A one-level wheel of 8 slots needs rounds for any delay above 8 ticks, and it visits the long timers again and again. Kernels use **hierarchical** wheels: a fine wheel for the next ticks, and a coarse wheel whose slots each cover one full turn of the fine wheel. A timer of a coarse slot moves down to the fine wheel once, when its turn comes.

**Your task.** Complete a two-level wheel for delays from 1 to 63 ticks: `hw_init`, `hw_add(w, delay, id)` and `hw_tick(w, fired, cap)`, which advances one tick and returns the ids that fire at it, in any order. The fine wheel has 8 slots of 1 tick, the coarse one 8 slots of 8 ticks; no entry has a rounds counter. Up to 32 timers.

**Example.** at tick 0, add delay 3 (id 1) and delay 20 (id 2): id 1 fires at tick 3 and id 2 at tick 20. id 2 sits in the coarse wheel until tick 16, then moves to fine slot 4.

**Hint.** put a timer that ends within the current fine turn into the fine wheel (slot `end & 7`); otherwise into the coarse slot `(end >> 3) & 7`. When the fine pointer wraps to slot 0, move the timers of the coarse slot of the new turn down into the fine wheel by their `end & 7` (§9.4). Store the end tick in each entry.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P9.06_two_level_wheel.c`. Try the problem first.
