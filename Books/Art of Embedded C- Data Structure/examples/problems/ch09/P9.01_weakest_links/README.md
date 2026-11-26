# P9.01 (E) — The three weakest radio links

Chapter 9, §9.2. Level: **Easy**.

**The situation.** The gateway logs the signal strength (RSSI, in dBm: −40 is strong, −110 is weak) of every packet. Once a day it reports the three weakest packets, so that a technician can move an antenna. A day has thousands of packets; the gateway must not store them all.

**Your task.** Complete `weakest3`: from the n packets `p[0..n)`, write the three with the lowest RSSI to `out`, weakest first, and return how many it wrote (3, or n if n < 3). For equal RSSI values, any of them may be kept. Use O(1) extra memory: no copy of the array.

**Example.** RSSI −70, −95, −60, −101, −88, −99 → out: −101, −99, −95; returns 3.

**Hint.** a heap of size 3 with the **strongest** of the three at the root (§9.2, top-k): a new packet replaces the root only if it is weaker. At the end, sort the three.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P9.01_weakest_links.c`. Try the problem first.
