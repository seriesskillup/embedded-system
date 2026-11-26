# P4.07 (E) — Hand over a pair of readings

Chapter 4, §4.5. Level: **Easy**.

**The situation.** The ADC interrupt of the gateway measures the box temperature and the supply voltage, one after the other, and hands the **pair** to the main loop. A pair must never mix two measurements. The main loop is sometimes slow; then the interrupt keeps the pair that is waiting and counts the new one as skipped.

**Your task.** Complete `pair_put` (the interrupt) and `pair_take` (the main loop) for a mailbox with one `volatile` flag `full`. Use `COMPILER_BARRIER()` where the order of the data and the flag matters.

**Example.** put(231, 3301) → true; put(232, 3299) → false (skipped = 1); take → 231, 3301; take → false.

**Hint.** the interrupt writes the data only while `full == 0`, then sets it; the main loop reads only while `full == 1`, then clears it (§4.5).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P4.07_adc_mailbox.c`. Try the problem first.
