# P8.05 (M) — Service commands by hash

Chapter 8, §8.3. Level: **Medium**.

**The situation.** The gateway also takes text commands from the service port: `LED`, `LED?`, `TEMP?`, `STAT?`, `RESET`, `NODES?`, `SAVE` and `TIME?`. A chain of `strcmp` calls is slow for the last command, and the list will grow.

**Your task.** Complete `cmd_build` and `cmd_find`. `cmd_build` puts the `n` command words (n ≤ 16) in a table of 32 slots, with linear probing. `cmd_find` returns the index of a word in the list, or -1.

**Example.** after `cmd_build(words, 8)`: `cmd_find("TEMP?")` → 2; `cmd_find("TEMP")` → -1.

**Hint.** FNV-1a of the word (§8.3), the top 5 bits of `hash_mix32` of it as the home slot, linear probing (§8.4); after the lookup, compare the whole word: two words can have the same hash.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P8.05_command_words.c`. Try the problem first.
