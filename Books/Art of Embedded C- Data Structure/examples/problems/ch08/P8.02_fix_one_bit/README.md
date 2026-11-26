# P8.02 (M) — Repair one flipped bit

Chapter 8, §8.1.4. Level: **Medium**.

**The situation.** A data packet of 17 bytes (15 bytes and the CRC-16 of §8.1.4) arrives with a bad CRC. For a short packet, the CRC-16 can do more than detect: if exactly one bit flipped, the CRC tells which one, because every single-bit error gives a different CRC.

**Your task.** Complete `fix_one_bit`. `p[0..len)` holds the data and the 2 CRC bytes (high byte first) at the end. If the CRC is right, return -1. If one flipped bit (anywhere, also in the CRC) explains the error, flip it back and return its bit number (`8 × byte + bit`, bit 0 = least significant). Otherwise return -2 and leave `p` unchanged. `len` ≤ 64.

**Example.** flip bit 3 of byte 5 of a good packet → `fix_one_bit` returns 43, and the packet is good again.

**Hint.** the simple way: try each of the `8 × len` bits, flip, check, flip back (O(len²)). Better: the CRC of the error alone depends only on the place of the bit; compare `crc(received) ^ crc(good)`… try the simple way first.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P8.02_fix_one_bit.c`. Try the problem first.
