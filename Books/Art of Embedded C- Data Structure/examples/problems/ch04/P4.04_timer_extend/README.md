# P4.04 (M) — Extend a 16-bit timer to 32 bits

Chapter 4, §4.3. Level: **Medium**.

**The situation.** The gateway times the gaps between radio bytes with a 16-bit hardware timer that counts microseconds and wraps every 65.536 ms. On each wrap, the overflow interrupt increments `ovf`, a 32-bit word that only it writes. The main loop needs a 32-bit microsecond time: `ovf` in the high half, the counter in the low half. In this problem the overflow interrupt runs at once when the counter wraps (Problem P4.09 handles the case where it is still pending).

**Your task.** Complete `us32_now(t)`: return the 32-bit time, never a value that is 65 536 µs off. Read `ovf` with `rd()` and the counter with `t->cnt()`; the test can wrap the counter and run the interrupt inside any of these calls.

**Example.** `ovf = 4`, the counter is 65 535. It wraps between your loads: a plain read gives 4:0 (65 536 µs behind) or 5:65535 (65 536 µs ahead).

**Hint.** the hi-lo-hi pattern of §4.3, with `ovf` as the high word.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P4.04_timer_extend.c`. Try the problem first.
