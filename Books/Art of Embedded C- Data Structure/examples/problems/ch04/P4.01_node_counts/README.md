# P4.01 (E) — Packets per node since the last report

Chapter 4, §4.2. Level: **Easy**.

**The situation.** The radio interrupt counts the packets of each of the 16 nodes in `rx[16]`: it is the only writer, and it never resets them. Every report period, the main loop needs the packets of each node **since the last report**. The counters run for years, so each one wraps around 2³².

**Your task.** Complete `per_node(rx, last, out)`: for each node `i`, write the packets since the last call into `out[i]`, and remember the current count in `last[i]` (the main loop's own array). Read each counter once.

**Example.** `rx[3]` was 0xFFFFFFFE at the last report and is 5 now: `out[3]` = 7.

**Hint.** one load per counter, then an unsigned subtraction: it is right across the wrap (§4.2).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P4.01_node_counts.c`. Try the problem first.
