# P3.03 (M) — Merge two sorted logs in place

Chapter 3, §3.2. Level: **Medium**.

**The situation.** Two radio channels log the time stamps of their packets, each log sorted. The first buffer has room for both logs at its end. RAM is too small for a third buffer.

**Your task.** Complete `merge_logs`. `a` holds `na` sorted values and has room for `na + nb`; `b` holds `nb` sorted values. Merge `b` into `a`, so that `a[0..na+nb)` is sorted.

**Example.** `a = {1, 4, 9, _, _}`, `b = {2, 10}` → `a = {1, 2, 4, 9, 10}`.

**Hint.** Fill `a` from the back, with a write index at `na + nb − 1`. Why is no value of `a` overwritten before it is read?

```c
void merge_logs(uint32_t *a, size_t na, const uint32_t *b, size_t nb);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P3.03_merge_logs.c`. Try the problem first.
