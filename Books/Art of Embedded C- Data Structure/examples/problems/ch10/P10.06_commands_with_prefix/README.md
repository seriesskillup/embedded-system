# P10.06 (M) — The commands with a prefix, in order

Chapter 10, §10.4. Level: **Medium**.

**The situation.** The console's `help s` lists every command that begins with `s`, in alphabetical order, so that the technician sees which short forms are taken.

**Your task.** Complete `with_prefix`: write to `out` (pointers into `cmds`, at most `cap`) every command of `cmds[0..n)` that begins with `prefix`, in alphabetical order, and return how many there are. An empty prefix lists all. The commands are distinct, lower case, at most 15 letters, in any order, n ≤ 64.

**Example.** commands list, log, node, remove, save, stat, status, time, timers; prefix `s` → save, stat, status; prefix `t` → time, timers.

**Hint.** a depth-first walk below the node where the prefix ends, with an explicit stack of nodes (§10.3, §10.4); if the children of every node are kept in letter order, the walk visits the words in alphabetical order (a word comes before the longer words that begin with it).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P10.06_commands_with_prefix.c`. Try the problem first.
