# P13.01 (E) — Does it fit? The RAM budget of the parts

Chapter 13, §13.3. Level: **Easy**.

**The situation.** The gateway's RAM is shared by the parts of every chapter, the Arduino core's own buffers, the stack and a reserve for what nobody measured. Before a new part joins, the designer adds it to the budget: if the total passes the RAM, or eats into the reserve, the part must shrink first (as the box temperature did, from 21.6 KB to 366 bytes).

**Your task.** Complete `budget(parts, n, ram, reserve_pct, &worst)`: the sum of the parts (bytes), plus the reserve (`reserve_pct` % of `ram`, rounded up), compared with `ram`. Return the free bytes left (negative when it does not fit), and set `worst` to the index of the largest part (the lowest index on a tie; 0 when `n == 0`).

**Example.** Parts 5 240, 4 000 and 2 048 bytes in 32 768 with a reserve of 10 %: 5 240 + 4 000 + 2 048 + 3 277 = 14 565, so 18 203 bytes left; the largest is part 0.

**Hint.** add in a 32-bit unsigned type, then convert; the reserve is `(ram * pct + 99) / 100` (§13.3).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P13.01_ram_budget.c`. Try the problem first.
