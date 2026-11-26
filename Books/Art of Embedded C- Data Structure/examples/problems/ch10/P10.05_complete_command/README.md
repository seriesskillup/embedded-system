# P10.05 (M) — Complete a command

Chapter 10, §10.4. Level: **Medium**.

**The situation.** When the technician presses Tab after an ambiguous short form, the console completes it as far as all matching commands agree, as a shell does.

**Your task.** Complete `complete`: from the n commands `cmds[0..n)` (distinct, lower case, at most 15 letters) and the input `in`, write to `out` the longest string that begins with `in` and with which every command that begins with `in` also begins. Return its length, or 0 (and `out` = "") if no command begins with `in`. The commands come in any order.

**Example.** commands list, log, node, remove, save, stat, status, time, timers: `st` → `stat`; `ti` → `time`; `l` → `l`; `sa` → `save`; `x` → 0.

**Hint.** build a trie of the commands (§10.4), follow the input, then go down while the node has exactly one child and no command ends at it.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P10.05_complete_command.c`. Try the problem first.
