# P13.03 (E) — One log from two: merge by time

Chapter 13, §13.2. Level: **Easy**.

**The situation.** The gateway keeps two logs: the receive path's events (Chapter 5) and the packet records (Chapter 10), each oldest first, each with a time in milliseconds. Chapter 13 keeps them apart, because different contexts write them; the technician still wants one list in time order when something goes wrong. The times wrap after 49.7 days.

**Your task.** Complete `merge_logs(a, na, b, nb, out)`: merge two arrays of records, each sorted by time with the wrap-safe order, into `out` (room for `na + nb`), in time order; on equal times, `a` first. Return the number of records written.

**Example.** `a` = {100 ev, 300 ev}, `b` = {200 rec, 300 rec} → 100 ev, 200 rec, 300 ev, 300 rec.

**Hint.** two indices, as the merge of a merge sort; compare with `(int32_t)(x − y) < 0`, never with `<` on the raw times (§13.2, Chapter 5 §5.1.2).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P13.03_merge_logs.c`. Try the problem first.
