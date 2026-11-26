# P1.03 (E) — Scratch memory with a mark

Chapter 1, §1.3. Level: **Easy**.

**The situation.** The mesh table of Chapter 12 needs 408 bytes of scratch for one rebuild, once per period; other parts need scratch at other moments. Instead of a heap, the gateway keeps one static arena: a part takes scratch, uses it, and gives back everything it took at once by going back to a **mark**.

**Your task.** Complete `arena_alloc` (aligned to 4, NULL when it does not fit), `arena_mark` (the current position) and `arena_release(a, mark)` (free everything taken after the mark). Also keep `peak`: the most bytes ever in use.

**Example.** Size 100: alloc 3 → offset 0; mark = 3; alloc 8 → offset 4 (aligned); release(mark); alloc 8 → 4 again; peak 12.

**Hint.** a bump pointer: the next free offset, rounded up to 4; a mark is that offset; release sets it back (§1.3).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P1.03_arena_mark.c`. Try the problem first.
