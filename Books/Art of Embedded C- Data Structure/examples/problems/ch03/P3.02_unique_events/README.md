# P3.02 (E) — Remove repeated event codes

Chapter 3, §3.2. Level: **Easy**.

**The situation.** The gateway's event log, sorted by event code for a summary, has many codes in a row. The summary needs each code once.

**Your task.** Complete `unique_sorted`. Keep the first copy of each code, in place and in order, and return the new length.

**Example.** `{2, 2, 5, 7, 7, 7, 9}` becomes `{2, 5, 7, 9, …}`; the function returns 4.

**Hint.** Keep `a[i]` when it differs from the last kept value, `a[k − 1]`. What must happen when `n` is 0?

```c
size_t unique_sorted(uint16_t *a, size_t n);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P3.02_unique_events.c`. Try the problem first.
