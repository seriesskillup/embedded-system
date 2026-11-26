# P9.04 (M) — Raise the priority of a waiting message

Chapter 9, §9.3. Level: **Medium**.

**The situation.** The gateway sends its uplink messages from a queue ordered by priority: reports are low, a node join is medium, the irrigation alarm is high. A report that has waited too long, or a message that becomes urgent, must move up without being taken out and put back.

**Your task.** Complete the four functions of a max-heap of up to 16 messages with a position table: `mq_init`, `mq_add(q, id, prio)` (false when full or when id is already waiting), `mq_raise(q, id, prio)` (set a higher priority; false if id is not waiting or the new priority is not higher), and `mq_pop(q, &id)` (the highest priority; equal priorities: any order). Each must be O(log n).

**Example.** `add(1, 10)`, `add(2, 30)`, `add(3, 20)`, `raise(1, 40)` → pops 1, 2, 3.

**Hint.** a raise only makes an item larger, so it can only climb: write the new priority at `pos[id]`, then climb as in Listing 9.2, updating `pos[]` of both items at every swap (§9.3).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P9.04_raise_priority.c`. Try the problem first.
