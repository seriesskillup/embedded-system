# P13.06 (M) — The worst pass of the main loop

Chapter 13, §13.4. Level: **Medium**.

**The situation.** One pass of the gateway's main loop does a little of everything: it empties the receive ring, gives one packet to the front end, runs the timers that are due, writes one line of a long answer, and copies what the USB buffer takes. Each step has a worst case, and some steps run only when something is due. The designer needs the worst pass, and which step makes it.

**Your task.** Complete `worst_pass(steps, n, &which)`: each step has a time per item (µs), a maximum number of items per pass, and a flag `every` (true: it runs every pass; false: it runs only when due, at most once per pass, and two such steps never both run in the same pass, because each has its own period). Return the worst pass: the sum of `every` steps at their maximum, plus the largest of the other steps at their maximum; set `which` to that step (−1 if there is none).

**Example.** Ring 64 × 2 µs (every), one packet 300 µs (every), the mesh rebuild 900 µs (due), the save 4 000 µs (due): 128 + 300 + 4 000 = 4 428 µs, the save.

**Hint.** two sums: one over the `every` steps, one maximum over the others (§13.4).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P13.06_worst_pass.c`. Try the problem first.
