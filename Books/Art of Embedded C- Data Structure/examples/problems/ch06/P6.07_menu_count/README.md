# P6.07 (E) — Count the items of the settings tree

Chapter 6, §6.4. Level: **Easy**.

**The situation.** The gateway's settings tree is in flash (§6.4). Each item has a pointer to its first sub-item (`child`) and to the next item on the same level (`next`). The menu has at most 8 levels, but one level can have many items.

**Your task.** Complete `menu_count`. Return the number of items in the menu that starts at `m`: `m`, the items after it on its level, and all their sub-items. `m` can be `NULL` (0 items). The recursion depth must grow with the number of levels, not with the number of items on a level.

**Example.** Root → {A → {A1, A2}, B} has 5 items. A level of 1 000 items with no sub-items has 1 000 items, and the call depth stays 1.

**Hint.** Recurse into `child` (one call per level); walk `next` with a loop (§6.1.2: the last call can be a loop).

```c
typedef struct item {
    const struct item *child;   /* first sub-item, or NULL */
    const struct item *next;    /* next item on the same level, or NULL */
} item_t;

size_t menu_count(const item_t *m);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P6.07_menu_count.c`. Try the problem first.
