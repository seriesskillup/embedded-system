# P8.04 (E) — Did the gateway lose a packet?

Chapter 8, §8.2. Level: **Easy**.

**The situation.** A node logs the type byte of every packet it sends; the gateway logs the type byte of every packet it receives. The order can differ (retries), but if no packet was lost and none was added, both logs hold the same types the same number of times.

**Your task.** Complete `same_types`. Return true if `a[0..na)` and `b[0..nb)` hold the same type bytes, each the same number of times.

**Example.** {'D', 'H', 'D'} and {'D', 'D', 'H'} → true; {'D', 'H'} and {'D', 'D'} → false.

**Hint.** one table of 256 counters: +1 for each byte of `a`, −1 for each byte of `b`; then every counter must be 0. No sort is needed.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P8.04_same_types.c`. Try the problem first.
