# Chapter 6 — Stacks

| File / folder | Context | What it shows |
|---|---|---|
| `stacks.h`, `stacks.c` | host-test, target | §6.2 the stack in an array, and the undo stack on a ring that forgets its oldest entry; §6.3 the monotonic stack (the first wetter reading after each one) and the backward jump with no stack; §6.4 a tree walked with an explicit stack of 8 entries, and a setting found by its path |
| `test_stacks.c` | host-test | the stack, the undo stack against a model, the three ways to the waits on 5 000 random logs, the walk against the recursive reference, a tree that is too deep |
| `contrast.h`, `contrast.c`, `test_contrast.c` | host-test | an undo stack that refuses when full, the forward search, the recursive walk; prints the numbers of the design-choice tables |
| `lab/` | target | the three labs of the chapter (Lab Manual, Chapter 6) |
| `project_settings/` | host and target | the chapter project: the gateway's settings console and its dry-spell watch (§7.8.2) |

The practice problems are in `../problems/ch06/`.

## Build and run

```
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_stacks.c stacks.c contrast.c -o t && ./t
gcc -std=c17 -Wall -Wextra -fsanitize=address,undefined test_contrast.c contrast.c stacks.c -o tc && ./tc
arm-none-eabi-gcc -std=c17 -mcpu=cortex-m0plus -mthumb -Os -fstack-usage -c stacks.c
```

`./tc` prints the numbers of the book:

```
6.2 11 changes, 8 entries: refuse when full undoes 8 (first: change 8, the 3 newest are lost); forget the oldest undoes 8 (first: change 11, the 3 oldest are lost)
6.3 a drying log of 256: forward search 32640 comparisons
6.3 a drying day of 1440: forward search 1036080 comparisons; the stack at most 2880 pushes and pops
6.3 a noisy day of 1440: forward search 26624 comparisons
6.4 a chain of 12: recursive walk visits 12, 12 levels deep; menu_walk visits 9 and returns false
6.4 a chain of 100: recursive walk visits 100, 100 levels deep; menu_walk visits 9 and returns false
```

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Function | Flash | Stack |
|---|---|---|
| `stk_push` / `stk_pop` | `static inline`: a few instructions at the call | 0 |
| `undo_push` / `undo_pop` | 42 B / 40 B | 8 B / 8 B |
| `next_wetter` / `next_wetter_back` | 112 B / 72 B | 40 B / 32 B |
| `menu_walk` / `menu_find` | 90 B / 108 B | 64 B (8 pointers + saved registers) / 32 B |
| `menu_walk_rec` (`contrast.c`) | 58 B | **40 B per level**, no limit |

RAM: the undo stack of 8 entries is 44 bytes.
