# P5.04 (E) — A moving average of any power of 2

Chapter 5, §5.3. Level: **Easy**.

**The situation.** A moving average is the simplest smoothing: the gateway smooths the moisture of each node over its last 4, 8 or 16 readings before the field statistics (Chapter 11) use it. An N-tap FIR does N multiplications per sample; a running sum does one addition and one subtraction, whatever N is.

**Your task.** Complete `ma_init(m, k)` (N = 2ᵏ samples, 0 ≤ k ≤ 6) and `ma_step(m, x)`: the average of the last N inputs (the missing ones count as 0 at the start), rounded to nearest with `(sum + N/2) >> k`.

**Example.** k = 2 (N = 4), inputs 4, 8, 12, 16, 20 → 1, 3, 6, 10, 14.

**Hint.** keep the last N samples in a ring and a running sum: add the new sample, subtract the one that leaves (§5.3). The sum of 64 values of 16 bits needs 22 bits: an `int32_t`.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P5.04_moving_average.c`. Try the problem first.
