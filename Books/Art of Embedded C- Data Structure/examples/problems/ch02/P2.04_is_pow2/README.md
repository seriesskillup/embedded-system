# P2.04 (E) — Check a window size

Chapter 2, §2.3. Level: **Easy**.

**The situation.** A configuration sets the size of a node's duplicate window. The code uses `seq & (size − 1)` for the bit of a sequence number, so the size must be a power of 2.

**Your task.** Write `bool is_pow2(uint32_t x)` that returns true when `x` is a power of 2 (1, 2, 4, …, 2³¹).

**Example.** `is_pow2(64)` = true; `is_pow2(96)` = false; `is_pow2(0)` = false.

**Hint.** One expression from §2.1.2. What must happen for 0?

```c
bool is_pow2(uint32_t x);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P2.04_is_pow2.c`. Try the problem first.
