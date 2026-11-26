# P9.05 (E) — Where does a timer go in the wheel?

Chapter 9, §9.4. Level: **Easy**.

**The situation.** A protocol stack on a wheel of S slots (a power of 2) starts thousands of timers. Each start must find the slot and the rounds left in a few instructions, and a debug tool must say at which tick an entry will fire.

**Your task.** Complete `wheel_place(now, delay, slots, &slot, &rounds)` for a delay of at least 1 tick (the pointer is at slot `now % slots`; it moves first, then visits), and `wheel_fire_tick(now, slot, rounds, slots)`: the tick at which an entry placed at tick `now` fires. Use masks, not `%` or `/`, since `slots` is a power of 2 (pass `log2` of it too).

**Example.** now = 3, delay = 21, 8 slots → slot 0, rounds 2; it fires at tick 24.

**Hint.** slot = `(now + delay) & (slots − 1)`, rounds = `(delay − 1) >> log2`; the first visit of the slot is `((slot − now − 1) & (slots − 1)) + 1` ticks away, and each round adds `slots` ticks (§9.4).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P9.05_wheel_slot.c`. Try the problem first.
