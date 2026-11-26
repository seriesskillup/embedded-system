# P13.02 (M) — How long may the main loop be away?

Chapter 13, §13.4. Level: **Medium**.

**The situation.** The radio interrupt stores one byte in the receive ring every 87 µs at 115 200 baud; the main loop empties the ring once per pass. If one pass of the main loop takes longer than the ring can hold, bytes are lost. The longest pass is the sum of what one pass may do: the parts' worst cases, plus the time the interrupts themselves take from it.

**Your task.** Complete `longest_pass_us(ring_n, byte_us, isr_us)`: the longest pass (in µs) the main loop may take without losing a byte, when the ring holds `ring_n` bytes, a byte comes every `byte_us`, and each byte's interrupt takes `isr_us` of the main loop's time. The ring may be full at the end of the pass but never overflow, and it is empty at the start. Then complete `fits(parts_us, n, ring_n, byte_us, isr_us)`: true when the sum of the parts' worst times is at most that limit.

**Example.** 64 bytes, 87 µs each, 3 µs per interrupt: in 64 × 87 = 5 568 µs, 64 interrupts take 192 µs, so the loop may use 5 568 − 192 = 5 376 µs.

**Hint.** the ring is full after `ring_n` bytes, which take `ring_n × byte_us`; during that time the interrupts take `ring_n × isr_us` of it; use 64-bit products (§13.4).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P13.02_ring_margin.c`. Try the problem first.
