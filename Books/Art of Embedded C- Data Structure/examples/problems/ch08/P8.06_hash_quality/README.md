# P8.06 (E) — Test a hash on your IDs

Chapter 8, §8.3. Level: **Easy**.

**The situation.** A new production batch comes with IDs in steps of 64. Before the gateway uses `hash_mix32` for it, the designer wants two numbers for the batch: how many of the 32 slots its 16 IDs use, and the largest number of IDs in one slot.

**Your task.** Complete `hash_quality(ids, n, bits, &used, &max_load)`: hash each of the `n` IDs with `hash_mix32(id, bits)` (given in `problem.h`), and report how many of the 2^bits slots get at least one ID, and the largest number of IDs that share one slot. No `malloc`: `bits` is at most 10.

**Example.** the 16 IDs `0x2F31A000 + 16 i` with `bits` = 5 → `used` = 13, `max_load` = 3 (Figure 8.4).

**Hint.** a direct-address table of counters, one per slot (§8.2): count, then one pass over the counters.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P8.06_hash_quality.c`. Try the problem first.
