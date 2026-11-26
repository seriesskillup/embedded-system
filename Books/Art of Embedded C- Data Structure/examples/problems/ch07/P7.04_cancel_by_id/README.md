# P7.04 (E) — Cancel a timer by its id

Chapter 7, §7.3. Level: **Easy**.

**The situation.** The irrigation controller keeps its pending timers in an intrusive list sorted by deadline (§7.3): each `valve_timer_t` contains its own `link_t`. The user presses STOP on valve 5: the firmware must remove the timer with that id from the list and give it back to the caller, who may start it again later.

**Your task.** Complete `cancel_by_id`. Remove the first timer with the given id and return it, or return `NULL` if no timer has that id. The list head is a dummy link (`head->next` is the first timer).

**Example.** list of ids 3, 5, 1 → `cancel_by_id(head, 5)` returns the timer with id 5; the list is 3, 1.

**Hint.** Keep a pointer to the link **before** the current timer, so that the unlink is one pointer change: `p->next = p->next->next`. Use `CONTAINER_OF` to read the id.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P7.04_cancel_by_id.c`. Try the problem first.
