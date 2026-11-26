# P12.03 (E) — When is the mesh one group?

Chapter 12, §12.3. Level: **Easy**.

**The situation.** After a power cut, the 16 nodes and the gateway start again and find their neighbours one link at a time. The gateway logs each new link in the order it is confirmed. The installer wants to know after which link the whole mesh was one group again: from then on, every node could reach the gateway.

**Your task.** Complete `one_group_after(n, a, b, m)`: links `a[k]`–`b[k]` arrive for `k = 0 … m − 1`; return the first `k` after which all `n` vertices (`n` ≤ 32) are in one group, or −1 if they never are. Use union-find with union by size.

**Example.** `n = 4`, links 0–1, 2–3, 0–1, 1–2: −1 after three links, one group after link 3: return 3.

**Hint.** count the groups: `n` at the start, one less for every union that joins two different groups (§12.3).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P12.03_one_group_when.c`. Try the problem first.
