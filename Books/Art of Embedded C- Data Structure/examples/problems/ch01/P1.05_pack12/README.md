# P1.05 (E) — Two 12-bit readings in three bytes

Chapter 1, §1.4. Level: **Easy**.

**The situation.** The ADC of the SAMD21 gives 12-bit values. The gateway keeps an hour of its reference sensor's readings, one per minute, in a log in RAM. Stored as `uint16_t`, every reading wastes 4 bits: 25 % of the log. Packing two readings into 3 bytes saves it.

**Your task.** Complete `pack12(v, n, out)` (write `n` readings, `n` even, two per 3 bytes: the first reading's 12 bits, then the second's; return the bytes written) and `unpack12(in, i)` (the reading `i`, read from the packed bytes in O(1)).

**Example.** `{0xABC, 0x123}` → `AB C1 23` (3 bytes); `unpack12(.., 1)` = `0x123`.

**Hint.** pair `k` lives in bytes `3k … 3k + 2`: byte 0 is the high 8 bits of the first value, byte 1 its low 4 bits and the high 4 of the second, byte 2 the low 8 of the second (§1.4).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P1.05_pack12.c`. Try the problem first.
