# P6.05 (M) — Expand a blink pattern command

Chapter 6, §6.4. Level: **Medium**.

**The situation.** The gateway's status LED gets its blink pattern from the console as a short command. A letter is one step of the pattern (`s` short, `l` long, `p` pause); `k[...]` repeats the part in brackets `k` times (k from 1 to 99). Brackets can nest up to 8 levels. The firmware has no heap and a small stack, so the parser uses an explicit stack of 8 entries (§6.4).

**Your task.** Complete `decode_repeat`. Write the expanded pattern into `out` (room for `cap` characters plus the final `'\0'`) and return its length. Return −1 if the command nests deeper than 8 levels, if the result does not fit, or if the brackets do not match.

**Example.** `"3[sp]2[l]"` → `"spspspll"` (8); `"2[l3[s]]"` → `"lssslsss"` (8); `"2[s"` → −1.

**Hint.** Push (k, where this part starts in `out`) at `[`. At `]`, pop, and copy `out[start..len)` k − 1 more times. Letters go straight into `out`. The stack is 8 entries of two numbers: 64 bytes, known at build time (§6.4).

```c
#define DECODE_DEPTH 8

int32_t decode_repeat(const char *cmd, char *out, size_t cap);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P6.05_decode_repeat.c`. Try the problem first.
