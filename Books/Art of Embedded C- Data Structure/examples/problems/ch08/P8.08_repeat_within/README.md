# P8.08 (M) — A repeat within the last k packets

Chapter 8, §8.4. Level: **Medium**.

**The situation.** A radio module can deliver the same packet twice when its acknowledgement is lost. Each packet has a 32-bit packet ID. A repeat comes soon: within the next `k` packets.

**Your task.** Complete `repeat_within`. Return true if two packets with the same ID are at most `k` places apart in `id[0..n)`. `k` ≤ 32.

**Example.** {7, 3, 9, 7}, k = 3 → true (3 apart); k = 2 → false.

**Hint.** a sliding window (Chapter 5) of the last `k` IDs, kept in a small hash set (§8.4): insert the new ID, remove the one that leaves the window. Removing needs tombstones.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P8.08_repeat_within.c`. Try the problem first.
