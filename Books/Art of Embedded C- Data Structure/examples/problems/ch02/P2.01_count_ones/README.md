# P2.01 (E) — Count the nodes heard

Chapter 2, §2.2. Level: **Easy**.

**The situation.** The gateway keeps the nodes heard this period as a set in one word: bit k = 1 means node k was heard. The period report shows how many were heard.

**Your task.** Write `int count_ones(uint32_t x)` that returns the number of 1 bits in `x`.

**Example.** `count_ones(0x58)` = 3 (`0101 1000`); `count_ones(0)` = 0; `count_ones(0xFFFFFFFF)` = 32.

**Hint.** Try Kernighan's loop and SWAR (§2.1.2). State the Big-O of each in terms of the number of 1 bits.

```c
int count_ones(uint32_t x);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P2.01_count_ones.c`. Try the problem first.
