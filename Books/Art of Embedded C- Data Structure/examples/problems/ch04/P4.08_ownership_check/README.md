# P4.08 (M) — Check the ownership table

Chapter 4, §4.5. Level: **Medium**.

**The situation.** Before a release, the gateway team lists every access to a shared variable: the variable, the context (main loop or interrupt), the kind (read, write, or read-modify-write), the size in bytes, and whether the access is inside a critical section. A review tool must flag three mistakes: **R1** two contexts write the variable and at least one of their writes is unprotected; **R2** the main loop does an unprotected read-modify-write of a variable that the interrupt writes; **R3** a variable wider than 4 bytes is written by one context and read without protection by the other.

**Your task.** Complete `check_owners(acc, n, flags, nvars)`: for each variable `v` (0 … `nvars − 1`) set `flags[v]` to the bits of the rules it breaks (`R1 = 1`, `R2 = 2`, `R3 = 4`), and return the number of variables with at least one bit.

**Example.** `count`: interrupt RMW, main WRITE unprotected → R1. `time64` (8 bytes): interrupt WRITE, main READ unprotected → R3.

**Hint.** first collect, per variable and per context, "writes", "unprotected writes", "unprotected RMW", "unprotected reads"; then apply the three rules. A RMW is also a write and a read (§4.2–§4.5).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P4.08_ownership_check.c`. Try the problem first.
