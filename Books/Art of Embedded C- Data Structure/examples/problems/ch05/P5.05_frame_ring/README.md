# P5.05 (M) — Whole packets through a byte ring

Chapter 5, §5.4. Level: **Medium**.

**The situation.** The fast radio link of §5.5 hands the gateway whole packets. They wait in a byte ring between the interrupt and the main loop: a length byte, then the packet. The main loop must never see half a packet, and the interrupt must never stop to wait.

**Your task.** Complete `fr_put(r, p, n)` and `fr_get(r, out, cap)` for the ring `frame_ring_t` of 64 bytes with free-running counters. `fr_put` stores the length byte `n` (1 to 32) and the `n` bytes **all or nothing**: when they do not fit, it stores nothing and returns false. It publishes `wr` **once**, after the last byte. `fr_get` copies the oldest packet into `out` and returns its length, or 0 when the ring is empty (or the packet is longer than `cap`: then leave it in the ring).

**Example.** `fr_put` of 10 bytes, of 20 bytes, of 40 bytes → true, true, false (11 + 21 + 41 > 64); `fr_get` → 10, then 20, then 0.

**Hint.** room = 64 − (wr − rd); the packet needs n + 1 bytes. Write all of them at `(wr + i) & 63`, then one store `wr = wr + n + 1` (§5.4, the batch with one publish).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P5.05_frame_ring.c`. Try the problem first.
