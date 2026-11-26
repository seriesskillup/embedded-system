# P1.06 (M) — A calibration table in half the flash

Chapter 1, §1.5. Level: **Medium**.

**The situation.** A calibration table of 256 rising 16-bit values costs 512 bytes of flash. Neighbouring values differ by less than 128, so the gateway stores the first value as 16 bits and each next one as an 8-bit **delta** (the difference to the one before): 257 bytes. A lookup must stay fast: the table keeps a full 16-bit value every 16 entries, so that no lookup adds more than 15 deltas.

**Your task.** Complete `delta_pack(in, n, base, delta)` (write `base[k] = in[16k]` for every block of 16, and `delta[i] = in[i] − in[i − 1]` as `int8_t`; `delta[0]` and the first entry of each block are unused; return false if a delta does not fit in −128 … 127) and `delta_get(base, delta, i)` (the value `i`).

**Example.** `in = {100, 103, 101, 110}`: `base[0] = 100`, deltas 3, −2, 9; `delta_get(.., 3)` = 110.

**Hint.** the value `i` is `base[i / 16]` plus the deltas `16 (i / 16) + 1 … i` (§1.5: a trade of time for flash, bounded by the block length).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P1.06_delta_table.c`. Try the problem first.
