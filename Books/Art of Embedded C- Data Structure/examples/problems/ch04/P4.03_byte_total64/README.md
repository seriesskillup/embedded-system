# P4.03 (E) — Read the 64-bit byte total

Chapter 4, §4.3. Level: **Easy**.

**The situation.** The gateway counts every byte the radio delivers, for its whole life, in 64 bits: two 32-bit words. The radio interrupt adds the length of each packet to the low word and carries into the high word: it stores `lo` first, then `hi` (only when the addition carried). The main loop prints the total in its report.

**Your task.** Complete `total_read(t)`: return the 64-bit total, never a torn value. Read every word with `rd()`: the test runs the interrupt inside `rd()`, at every position in turn.

**Example.** Before: `hi:lo = 2:0xFFFFFFF0`. The interrupt adds 32 between your two loads. A plain read returns `2:0x10` or `3:0xFFFFFFF0`; yours returns `2:0xFFFFFFF0` or `3:0x10`.

**Hint.** read `hi`, `lo`, `hi` again; repeat while the two `hi` differ (§4.3).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P4.03_byte_total64.c`. Try the problem first.
