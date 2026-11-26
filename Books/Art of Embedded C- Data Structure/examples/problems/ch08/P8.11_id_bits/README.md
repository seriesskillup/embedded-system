# P8.11 (M) — How many bits for a random ID?

Chapter 8, §8.5. Level: **Medium**.

**The situation.** A product gives each device a random ID at the factory. The designer knows the largest number of devices that can meet on one network, `n`, and the largest probability of a repeat that is acceptable, `p`.

**Your task.** Complete `id_bits`. Return the smallest number of bits `b` (1 to 64) so that `n` random IDs of `b` bits have a probability of at least one repeat that is at most `p`. Use the exact product of §8.5 (in `double`).

**Example.** n = 300, p = 0.001 → 26; n = 23, p = 0.5 → 9 (512 values).

**Hint.** start at 1 bit and grow; for each `b`, compute `1 − (1 − 0/m)(1 − 1/m) … (1 − (n−1)/m)` with m = 2^b. Stop early when a factor would be 0 or below (n > m).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P8.11_id_bits.c`. Try the problem first.
