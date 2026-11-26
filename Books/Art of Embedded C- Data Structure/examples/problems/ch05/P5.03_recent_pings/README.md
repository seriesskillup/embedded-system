# P5.03 (E) — Packets in the last 3 000 ms

Chapter 5, §5.3. Level: **Easy**.

**The situation.** The gateway counts the packets that one soil node sent in the last 3 000 ms, to spot a node that sends too often (a stuck button, a broken firmware). Each packet brings its time stamp from `millis()`, a 32-bit counter in milliseconds that wraps after about 49.7 days. The time stamps never go backwards, and at most 32 packets can arrive in any 3 000 ms.

**Your task.** Complete `recent_ping`. Add the new time stamp `t_ms` to the queue `q`, remove every stamp older than `t_ms − 3000` (a stamp exactly 3 000 ms old still counts), and return how many stamps remain.

**Example.** pings at 1, 100, 3001, 3002 → 1, 2, 3, 3.

**Hint.** A ring of 32 stamps with free-running counters (§5.2). Compare times with the wrap-safe difference (§5.1.2): `(uint32_t)(t_ms - q->t[...]) > 3000u` means "too old".

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P5.03_recent_pings.c`. Try the problem first.
