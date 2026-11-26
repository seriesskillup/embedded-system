# P8.10 (H) — Keep the 8 most recent nodes

Chapter 8, §8.4. Level: **Hard**.

**The situation.** A small repeater has room for the records of only 8 nodes. When a packet comes from a node that is not stored and the store is full, the record of the node that was heard least recently is dropped. Lookups happen for every packet, so both operations must be O(1).

**Your task.** Complete `lru_init`, `lru_get` and `lru_put`. `lru_get(id, &v)` returns true and the value of a stored node, and makes it the most recent. `lru_put(id, v)` stores or updates a node and makes it the most recent; if the store is full and the node is new, it first drops the least recent one.

**Example.** put 1..8, get 1, put 9 → node 2 is dropped (1 was used again).

**Hint.** a hash table from ID to a slot (§8.4) and a doubly linked list of the 8 slots in order of use (§7.2); the slots are a fixed pool (§7.4). Removing from the hash table needs a tombstone.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P8.10_lru_nodes.c`. Try the problem first.
