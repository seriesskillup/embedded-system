# P8.09 (M) — The longest run of received sequence numbers

Chapter 8, §8.4. Level: **Medium**.

**The situation.** After a bad night on the radio, the service tool lists the sequence numbers that the gateway received from one node, in arrival order, with repeats. The longest run of consecutive numbers (no wrap here) shows the longest time without a loss.

**Your task.** Complete `longest_run`. Return the length of the longest run `v, v+1, …, v+L−1` of numbers that all appear in `seq[0..n)`. `n` ≤ 1 000.

**Example.** {100, 4, 101, 200, 1, 3, 2, 101} → 4 (1, 2, 3, 4).

**Hint.** put every number in a hash set; start counting only at a value `v` whose `v − 1` is not in the set. Each number is then visited at most twice: O(n).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P8.09_longest_run.c`. Try the problem first.
