# P3.01 (E) — Compact the active channel list

Chapter 3, §3.2. Level: **Easy**.

**The situation.** The gateway keeps a list of the radio channels it scans. When a channel is switched off, its entry becomes 0. Before the list is sent to the radio module, the 0 entries must go.

**Your task.** Complete `compact_nonzero`. Move the non-zero IDs to the front of the array, in their original order, and write 0 into every entry after them. Return the number of non-zero IDs. Use no second array.

**Example.** `{3, 0, 7, 0, 0, 5}` becomes `{3, 7, 5, 0, 0, 0}`; the function returns 3.

**Hint.** A write index (§3.2). After the loop, fill the rest with 0.

```c
size_t compact_nonzero(uint8_t *ch, size_t n);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P3.01_compact_ids.c`. Try the problem first.
