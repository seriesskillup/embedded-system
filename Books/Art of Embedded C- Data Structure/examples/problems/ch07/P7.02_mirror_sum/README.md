# P7.02 (M) — The largest sum of mirror strain gauges

Chapter 7, §7.2. Level: **Medium**.

**The situation.** A load cell beam carries an even number `n` of strain gauges, placed in mirror pairs: gauge `i` and gauge `n − 1 − i` sit at the same distance from the centre. The readings arrive as a singly linked list, gauge 0 first. The firmware needs the **largest sum of a mirror pair**, to detect an uneven load. It has no array for the readings and must use O(1) extra memory.

**Your task.** Complete `mirror_max` and return the largest `key[i] + key[n − 1 − i]`. The list has an even length of at least 2. You may change the links, but restore the list before you return.

**Example.** `5 → 4 → 2 → 1` → pairs 5 + 1 and 4 + 2 → 6. `4 → 2 → 2 → 3` → 7.

**Hint.** Find the middle with fast and slow pointers, reverse the second half, walk both halves together, then reverse the second half back.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P7.02_mirror_sum.c`. Try the problem first.
