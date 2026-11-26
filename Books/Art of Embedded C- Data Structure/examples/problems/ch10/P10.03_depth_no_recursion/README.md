# P10.03 (E) — The depth without recursion

Chapter 10, §10.3. Level: **Easy**.

**The situation.** The command `status` reports the height of the node tree, so that a technician sees when it has grown into a chain, and the size of its widest level, which sets the queue of a level walk.

**Your task.** Complete `tree_depth`: return the height of the tree (0 for an empty tree) and write the number of nodes on its widest level to `*widest` (0 for an empty tree). No recursion; at most 255 nodes.

**Example.** IDs 50, 30, 70, 20, 40, 80, 45 inserted in that order → height 4, widest level 3 (20, 40, 80).

**Hint.** the level walk of §10.3 with a queue: note the end of the queue at the start of each level, and count the levels and the nodes of each one.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P10.03_depth_no_recursion.c`. Try the problem first.
