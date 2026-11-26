# P4.06 (M) — The longest time with interrupts off

Chapter 4, §4.4. Level: **Medium**.

**The situation.** A trace of the gateway firmware records every critical section: `ENTER` (save PRIMASK, disable) and `EXIT` (restore the saved PRIMASK), each with its cycle count. Sections may be nested: a function with its own critical section is called inside another one, and only the **outermost** `EXIT` enables interrupts again. The radio interrupt must start within 400 cycles; its entry takes 15 cycles on the Cortex-M0+.

**Your task.** Complete `longest_off(ev, n, &worst_latency)`: return the longest time, in cycles, that interrupts were off (from an outermost `ENTER` to its `EXIT`), and set `worst_latency` to that plus 15. Return 0 if interrupts were never off. The trace is well formed.

**Example.** `ENTER@100, ENTER@120, EXIT@150, EXIT@190, ENTER@500, EXIT@520` → 90 (100 to 190), latency 105.

**Hint.** count the depth; remember the time when it goes from 0 to 1; measure when it comes back to 0 (§4.4).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P4.06_irq_off_time.c`. Try the problem first.
