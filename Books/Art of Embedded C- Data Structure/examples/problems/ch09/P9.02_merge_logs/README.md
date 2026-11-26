# P9.02 (M) — Merge the logs of k nodes

Chapter 9, §9.2. Level: **Medium**.

**The situation.** After a radio outage, k soil nodes send their stored records at once. Each node's log is sorted by time (milliseconds of the gateway's clock, which may wrap past 2^32). The gateway must write one log, sorted by time, without sorting everything again.

**Your task.** Complete `merge_logs`: merge the k sorted logs `logs[0..k)`, with `len[i]` records each, into `out`, in time order. Compare times with the wrap-safe difference of §9.1.4. For equal times, the record of the lower log index comes first. Return the number of records written. k ≤ 16.

**Example.** log 0: t = 5, 9; log 1: t = 3, 9, 12 → out: 3, 5, 9 (log 0), 9 (log 1), 12.

**Hint.** a heap of the k first records, one per log (§9.2): pop the earliest, write it, then push the next record of the same log. Each record costs O(log k).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P9.02_merge_logs.c`. Try the problem first.
