# P2.05 (M) — Count the numbers received in a range that wraps

Chapter 2, §2.3. Level: **Medium**.

**The situation.** A gateway that forwards 8-bit frame numbers keeps a ring of 256 bits, `uint32_t seen[8]`: bit `k` says frame number `k` was received. To report the losses of the last `n` frames before the newest one, it counts the 1 bits in a range that may wrap from 255 to 0.

**Your task.** Complete `ring_count(seen, first, n)`: the number of 1 bits among the `n` bits that start at bit `first` (0 ≤ `first` ≤ 255, 0 ≤ `n` ≤ 256), going up and wrapping from bit 255 to bit 0. Work one word at a time with a mask, not one bit at a time.

**Example.** all of word 7 and bit 0 of word 0 set: `ring_count(seen, 250, 10)` = 7 (bits 250..255, then 0..3: six from word 7, one from word 0).

**Hint.** split a wrapping range into two plain ranges; in a plain range, each word gets one mask: `((1u << take) − 1u) << bit`, and a whole word is `0xFFFFFFFF` (`1u << 32` is undefined); count with popcount (§2.1.2, §2.3).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P2.05_ring_count.c`. Try the problem first.
