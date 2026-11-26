# P2.02 (E) — Build a bit-count table at start-up

Chapter 2, §2.2. Level: **Easy**.

**The situation.** A fast bit counter for the gateway's sets uses a 256-entry table in RAM, one byte of a set at a time. The table is built once, at start-up.

**Your task.** Write `void bits_table(uint8_t t[256])` that fills `t[i]` with the number of 1 bits of `i`, for `i` = 0 … 255, with one short step per entry.

**Example.** `t[0]` = 0, `t[1]` = 1, `t[7]` = 3, `t[255]` = 8.

**Hint.** `bits(i) = bits(i >> 1) + (i & 1)`: each entry reuses an earlier one. Reusing the answers of smaller problems is called dynamic programming (the algorithms book).

```c
void bits_table(uint8_t t[256]);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P2.02_bits_table.c`. Try the problem first.
