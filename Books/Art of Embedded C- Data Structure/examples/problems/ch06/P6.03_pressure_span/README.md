# P6.03 (M) — The span of each moisture reading

Chapter 6, §6.3. Level: **Medium**.

**The situation.** The gateway reads its reference soil sensor once per minute (raw moisture: higher is wetter). For each new reading it reports the **span**: the number of readings, up to and including this one, for which the soil has not been wetter than now: how long the field has been this dry or drier. A span of 1 means that the last reading was wetter. The readings arrive one by one: there is no array of the whole log.

**Your task.** Complete `span_next`. It gets one new reading and returns its span. The state `span_t` holds a stack of at most 64 entries of `(reading, span)`. If the stack is full, drop its **oldest** entry (the bottom) and continue; spans longer than the dropped history are then not exact, and the tests do not check that case.

**Example.** readings 100, 80, 60, 70, 60, 75, 85 → spans 1, 1, 1, 2, 1, 4, 6.

**Hint.** The monotonic stack of §6.3, looking back: pop every entry that is not higher than the new reading, and add up their spans.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P6.03_pressure_span.c`. Try the problem first.
