# P7.07 (E) — Is the pool still whole?

Chapter 7, §7.4. Level: **Easy**.

**The situation.** After a crash report from the field, the gateway's self-test checks its packet pool once a minute: a free list with a loop, a block that is both free and in use, or a free count that does not match would show a memory bug long before a packet is lost.

**Your task.** Complete `pool_check(p)`: walk the free list of the pool of §7.4 (the `pool_t` in `problem.h`) and return true only if every link points to the start of a block of this pool, no block appears twice, every block on the list has `in_use[i] == 0`, every block that is not on it has `in_use[i] == 1`, and the number of blocks on the list equals `free_now`. Stop after at most `POOL_BLOCKS` steps: a loop must not hang the self-test.

**Example.** a new pool → true; after a double free done without the check of §7.4 → false (the block is on the list twice).

**Hint.** one flag per block, "seen on the free list"; a link that is not a block start, or a block seen twice, ends the walk with false (§7.4).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P7.07_pool_check.c`. Try the problem first.
