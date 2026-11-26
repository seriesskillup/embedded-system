# P3.04 (E) — The hour that splits the traffic

Chapter 3, §3.3. Level: **Easy**.

**The situation.** The gateway counts the packets of each hour of the day. The planner looks for the hour `i` that splits the day's traffic evenly: the hours before it and the hours after it have the same total.

**Your task.** Complete `balance_index`. Return the first index `i` where `w[0] + … + w[i−1]` equals `w[i+1] + … + w[n−1]`, or −1 if there is none. Use O(1) extra memory.

**Example.** `{1, 7, 3, 6, 5, 6}` → 3 (1 + 7 + 3 = 11 = 5 + 6).

**Hint.** Compute the total once. Then walk once: right = total − left − `w[i]`. No prefix array is needed.

```c
int32_t balance_index(const uint16_t *w, size_t n);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P3.04_balance_index.c`. Try the problem first.
