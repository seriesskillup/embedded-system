# P6.01 (E) — Remove the deleted keys

Chapter 6, §6.2. Level: **Easy**.

**The situation.** A technician sets a node's 4-digit service code from the gateway's console with a phone app that sends every key as it is pressed; its delete key arrives as `*`, meaning "delete the last digit". Before the code is used, the gateway must remove every `*` and the digit that it deletes. A `*` with no digit before it does nothing.

**Your task.** Complete `keypad_clean`. Write the cleaned digits into `out` (with a `'\0'` at the end) and return their number. `out` has room for `cap` characters plus the `'\0'`; keep only the first `cap` digits if there are more.

**Example.** `"12*34**5"` → `"15"` (return 2); `"**7"` → `"7"`; `"1*"` → `""`.

**Hint.** `out` itself is the stack: a digit is a push, a `*` is a pop.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P6.01_keypad_clean.c`. Try the problem first.
