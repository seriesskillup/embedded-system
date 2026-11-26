# P2.07 (E) — How many flags changed?

Chapter 2, §2.4. Level: **Easy**.

**The situation.** The gateway keeps its event flags in a 32-bit word and remembers the word of the last pass of the main loop.

**Your task.** Write `int changed_bits(uint32_t before, uint32_t now)` that returns how many flags changed.

**Example.** `changed_bits(0x0F, 0x0C)` = 2; `changed_bits(5, 5)` = 0.

**Hint.** XOR marks the positions that differ; then count them (§2.1.2).

```c
int changed_bits(uint32_t before, uint32_t now);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P2.07_changed_bits.c`. Try the problem first.
