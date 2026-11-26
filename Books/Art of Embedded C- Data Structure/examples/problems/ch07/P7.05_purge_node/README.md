# P7.05 (M) — Drop the queued packets of a removed node

Chapter 7, §7.3. Level: **Medium**.

**The situation.** The technician removes a soil node that was dug up. Its packets still wait in the gateway's receive queue, an intrusive FIFO list with a tail pointer (§7.3); they must not reach the server, and their pool blocks must come back.

**Your task.** Complete `purge_node(q, id, freed, cap)`: unlink every queued packet whose `node_id` is `id`, keep the others in their order, keep `q->tail` and `q->n` right, and write the removed packets to `freed` (at most `cap`; return how many were removed). O(n), no second list.

**Example.** queue of the IDs `A B A C A` (A = `0x2F31A040`) → `purge_node(q, A, …)` returns 3; the queue is `B C`, and its tail is C.

**Hint.** keep the link **before** the current packet, as in `timer_cancel` (§7.3); when you unlink the last packet, the tail moves back to that link.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P7.05_purge_node.c`. Try the problem first.
