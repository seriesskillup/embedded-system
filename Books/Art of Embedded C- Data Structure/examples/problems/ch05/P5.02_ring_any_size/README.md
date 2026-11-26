# P5.02 (M) — A ring buffer of any size

Chapter 5, §5.2. Level: **Medium**.

**The situation.** The gateway keeps the last readings of one soil node in a queue of exactly **10** slots: one every 6 minutes, one hour, for the `node` command. 10 is not a power of 2, so the mask `& (N − 1)` of §5.1.2 cannot be used, and the Cortex-M0+ has no divide instruction, so `% 10` is a library call.

**Your task.** Complete `cq_put` (return `false` when full: the reading is dropped), `cq_get` (return `false` when empty) and `cq_count` for `cq_t`. Do not use `%` or `/`.

**Example.** put 1 … 10 → all `true`; put 11 → `false`; get → 1; put 11 → `true`; get ten times → 2 … 11.

**Hint.** Keep two indices in `0..9` and a count; move an index with "add 1, and if it is 10, make it 0" (compare and reset). Why can this ring use a count, although §5.2 warns about a shared count? (It is used by one side only, in the main loop.)

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P5.02_ring_any_size.c`. Try the problem first.
