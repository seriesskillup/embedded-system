# P5.06 (M) — The waiting bytes in at most two pieces

Chapter 5, §5.4. Level: **Medium**.

**The situation.** The gateway forwards the bytes of its receive ring to USB with one block call, `write(ptr, len)`, which is much faster than one call per byte. But the waiting bytes of a ring may run past the end of the array and continue at slot 0.

**Your task.** Complete `rb_spans(r, s)`: describe the waiting bytes as at most two pieces of the array, the first from the read slot on, the second from slot 0 (`s->len[1]` is 0 when one piece is enough); return the total. Then `rb_consume(r, n)` frees the first `n` waiting bytes (at most as many as wait) with **one** store of `rd`.

**Example.** a ring of 16 slots, `rd = 14`, `wr = 19` → piece 1: slots 14–15 (2 bytes), piece 2: slots 0–2 (3 bytes), total 5.

**Hint.** the first piece ends at the end of the array or at the write slot, whichever comes first: `min(count, N − (rd & (N − 1)))`. The rest, if any, starts at slot 0.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P5.06_ring_spans.c`. Try the problem first.
