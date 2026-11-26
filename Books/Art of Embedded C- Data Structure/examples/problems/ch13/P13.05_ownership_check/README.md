# P13.05 (E) — Check the ownership table

Chapter 13, §13.4. Level: **Easy**.

**The situation.** Table 13.8 lists every variable shared between the interrupts and the main loop, who writes it and how it is protected. A review finds the mistakes that the table hides: a variable written by two contexts with no protection, or a wide variable (more than 32 bits, or a record) read by another context outside a critical section (Chapter 4).

**Your task.** Complete `check_owner(rows, n)`: each row has the bit set of contexts that write the variable, the bit set of contexts that read it, its width in bits, and whether every access is in a critical section. Return the index of the first row that is wrong, or −1: wrong when two or more contexts write it and `crit` is false, or when one context writes it, another reads it, its width is above 32 and `crit` is false.

**Example.** A counter written by the radio interrupt only, read by the main loop, 32 bits: fine. A 64-bit uptime read by the main loop without a critical section: wrong (unless it is read hi, lo, hi, which the row marks as `crit`).

**Hint.** two writers is `writers & (writers − 1)` not zero (Chapter 2, §2.1.2); "another context reads" is `readers & ~writers` not zero (§13.4).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P13.05_ownership_check.c`. Try the problem first.
