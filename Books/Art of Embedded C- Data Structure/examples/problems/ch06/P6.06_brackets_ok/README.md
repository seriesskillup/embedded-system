# P6.06 (E) — Check the brackets of a settings line

Chapter 6, §6.4. Level: **Easy**.

**The situation.** A settings line arrives on the console, for example `set{alarm[0](22)}`. Before it is parsed, the firmware checks that every `(`, `[` and `{` is closed by the right bracket, in the right order. It uses an explicit stack of 16 bytes.

**Your task.** Complete `brackets_ok`. Return 1 if the brackets match, 0 if they do not, and −1 if the line nests deeper than 16 levels. All other characters are ignored.

**Example.** `"set{alarm[0](22)}"` → 1; `"a(b]c"` → 0; `"(("` → 0; a line of 17 `(` followed by 17 `)` → −1.

**Hint.** Push the closing bracket you expect. At a closing bracket, the top of the stack must be the same character.

```c
int brackets_ok(const char *line);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P6.06_brackets_ok.c`. Try the problem first.
