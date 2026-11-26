# P3.08 (M) — A sine for any angle from a quarter table

Chapter 3, §3.4. Level: **Medium**.

**The situation.** The gateway computes the sun's height for its solar panel, and needs `sin` for any angle, in 0.1° units, as a Q15 value (32767 = 1.0). Flash holds only one quarter wave: `sin_q15_deg[91]`, one entry per whole degree from 0° to 90° (in `problem.h`).

**Your task.** Complete `sin_ddeg`. Return the sine of `a` (in 0.1°, any `int32_t` value, also negative) as Q15. Use the symmetry of the sine and linear interpolation between whole degrees. The error must be at most 3 against `round(32767 × sin)`.

**Example.** `sin_ddeg(300)` = 16383 (30°); `sin_ddeg(-900)` = −32767; `sin_ddeg(1805)` ≈ −286.

**Hint.** Bring `a` into 0 … 3599 first (careful: `%` of a negative number is negative). Quarter 1 is a mirror: `sin(180° − x)`; quarters 2 and 3 are the first two with the sign flipped. Then `i = a / 10`, `f = a % 10`, and interpolate between `i` and `i + 1` as in §3.4.

```c
int16_t sin_ddeg(int32_t a);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P3.08_sine_table.c`. Try the problem first.
