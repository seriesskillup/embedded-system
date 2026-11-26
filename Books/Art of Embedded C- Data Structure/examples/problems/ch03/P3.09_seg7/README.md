# P3.09 (E) — A 4-digit 7-segment display

Chapter 3, §3.4. Level: **Easy**.

**The situation.** The gateway's service panel has four digits of 7 segments that show its box temperature or a fault code. Each segment is one LED on one pin of a port: bit 0 = segment a (top), bit 1 = b (top right), bit 2 = c, bit 3 = d (bottom), bit 4 = e, bit 5 = f, bit 6 = g (middle); bit 7 (the dot) stays 0.

**Your task.** Complete `seg7` (one hex digit 0–15 → its segment pattern) and `seg7_show` (a 16-bit value → 4 patterns, the highest hex digit first).

**Example.** `seg7(0)` = `0x3F` (`0011 1111`: a–f on, g off); `seg7(1)` = `0x06`; `seg7_show(0x2A0F, out)` → `{0x5B, 0x77, 0x3F, 0x71}` ("2A0F").

**Hint.** A 16-entry `const uint8_t` table in flash, indexed by the digit (§3.4). Digits: 0 `0x3F`, 1 `0x06`, 2 `0x5B`, 3 `0x4F`, 4 `0x66`, 5 `0x6D`, 6 `0x7D`, 7 `0x07`, 8 `0x7F`, 9 `0x6F`, A `0x77`, b `0x7C`, C `0x39`, d `0x5E`, E `0x79`, F `0x71`. The digits of `v`: `(v >> 12) & 0xF`, … (Chapter 2).

```c
uint8_t seg7(uint8_t digit);                 /* digit 0..15 */
void    seg7_show(uint16_t v, uint8_t out[4]);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P3.09_seg7.c`. Try the problem first.
