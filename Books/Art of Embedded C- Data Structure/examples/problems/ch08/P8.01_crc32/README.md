# P8.01 (M) — CRC-32 for a firmware image

Chapter 8, §8.1.4. Level: **Medium**.

**The situation.** A firmware update arrives in blocks; the whole image of 40 KB ends with a CRC-32, the same CRC as in Ethernet and ZIP files. A 16-bit CRC is too short for so many bytes (§8.1.4).

**Your task.** Complete `crc32`: the reflected CRC-32 (polynomial `0xEDB88320` in the reflected form, start value `0xFFFFFFFF`, final XOR `0xFFFFFFFF`).

**Example.** `crc32("123456789", 9)` → `0xCBF43926` (the published check value).

**Hint.** in the reflected form the register shifts right, and the bit that leaves is bit 0: `crc = (crc >> 1) ^ (0xEDB88320 & −(crc & 1))`, 8 times per byte, after `crc ^= byte`.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P8.01_crc32.c`. Try the problem first.
