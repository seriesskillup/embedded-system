# P4.05 (E) — A consistent copy with a sequence counter

Chapter 4, §4.4. Level: **Easy**.

**The situation.** For each node the radio interrupt keeps its last packet: `{seq, moisture, battery_mv}`, three 32-bit words, and a **sequence counter** `gen`. It writes `gen + 1` (odd: writing), then the three fields, then `gen + 2` (even: done). The main loop must copy a record without disabling interrupts: the console reads it while packets arrive.

**Your task.** Complete `snap_read(r, out)`: copy the three fields so that they come from one packet. Read every word with `rd()`; return the number of times you had to start again.

**Example.** The interrupt writes packet 8 while you copy packet 7: your copy has `seq` 7 and `moisture` of packet 8. Start again.

**Hint.** read `gen`; copy the fields; read `gen` again; repeat while it changed or was odd (§4.4).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P4.05_seq_snapshot.c`. Try the problem first.
