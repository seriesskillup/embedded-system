# P5.08 (M) — A half that ends early: the idle line

Chapter 5, §5.5. Level: **Medium**.

**The situation.** The fast radio link of §5.5 does not always fill a whole half: after the last packet of a burst the line goes quiet. The UART sees the silence (an **idle line**), and the gateway must hand over the part of the half that is full now, not wait for bytes that may never come. The DMA then goes on at the start of the other half.

**Your task.** Complete the three functions for `idle_pp_t` (two halves of `half` bytes). `ipp_done(p, h, n)` is the interrupt: half `h` ends with `n` bytes (`n == half` when it is full, less on an idle line); count an overrun when the other half, where the DMA goes on, is still held by the main loop; mark half `h` ready with its length. `ipp_take(p, &h)` returns the length of the next ready half in the order 0, 1, 0, … (0 when it is not ready), and `ipp_release(p, h)` frees it.

**Example.** half = 8: done(0, 8) → take → 8 (half 0), release; done(1, 3) → take → 3 (half 1); take → 0. Then done(0, 5) while half 1 is still taken → one overrun.

**Hint.** one byte per half for its length, and the `ready_mask` of §5.5. The test of the overrun looks at the **other** half, `h ^ 1`, because the DMA writes there next.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P5.08_idle_halves.c`. Try the problem first.
