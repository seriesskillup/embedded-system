# P1.02 (M) — Two packets that fill the slot

Chapter 1, §1.2. Level: **Medium**.

**The situation.** The uplink sends in slots of a fixed size. To use a slot fully, the gateway looks for two queued packets whose lengths add up to exactly the free space. The lengths are kept sorted. Trying every pair is O(n²); the queue can hold a few hundred packets.

**Your task.** Complete `pair_for(len, n, space, &i, &j)`: find `i < j` with `len[i] + len[j] == space` in the sorted array `len[0..n)`, in O(n); return false if there is none.

**Example.** `len = {10, 12, 17, 20, 26}`, `space = 37`: 17 + 20 (i = 2, j = 3), or 11 + 26 if there were an 11. `space = 100`: false.

**Hint.** two indices, one at each end: if the sum is too small, move the left one right; if too large, the right one left (§1.2: one pass, O(n)).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P1.02_fill_the_slot.c`. Try the problem first.
