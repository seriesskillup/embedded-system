# P2.03 (E) — An LED bar wired in reverse

Chapter 2, §2.2. Level: **Easy**.

**The situation.** A service board shows 8 nodes of the gateway's heard set on 8 LEDs, but the LEDs are wired to the port in reverse order: bit 0 drives the last LED. The software must reverse the bits of each pattern before it writes the port.

**Your task.** Write `uint8_t reverse8(uint8_t b)` that returns `b` with its bit order reversed (bit 0 ↔ bit 7, bit 1 ↔ bit 6, …).

**Example.** `reverse8(0x01)` = `0x80`; `reverse8(0xB6)` (`1011 0110`) = `0x6D` (`0110 1101`).

**Hint.** Shift the result left and insert one bit of `b` at a time. On a Cortex-M3 and above, compare with the `RBIT` instruction.

```c
uint8_t reverse8(uint8_t b);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P2.03_reverse_bits.c`. Try the problem first.
