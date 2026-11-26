# P7.06 (M) — Share a packet RAM between radio channels

Chapter 7, §7.4. Level: **Medium**.

**The situation.** A radio gateway has a packet RAM of **64 units** of 16 bytes (1 KB). Each radio channel asks for a run of consecutive units for its packet (1 to 64 units) and gives all its units back when the packet is sent. A fixed-block pool (§7.4) does not fit here, because the requests have different sizes.

**Your task.** Complete `arena_alloc` and `arena_free` for `arena_t` (one byte per unit: 0 = free, else the owner id 1 … 255). `arena_alloc` finds the **first** run of `units` free units (the lowest start index), marks them with `owner`, and returns the start index, or −1 if no run is long enough. `arena_free` frees every unit of `owner` and returns how many it freed.

**Example.** alloc(4, 1) → 0; alloc(4, 2) → 4; free(1) → 4; alloc(2, 3) → 0; alloc(5, 4) → 8.

**Hint.** One pass with a counter of free units in a row; reset it at a used unit. What happens after many allocations of mixed sizes? This is the fragmentation of §7.4, in a small form.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P7.06_unit_arena.c`. Try the problem first.
