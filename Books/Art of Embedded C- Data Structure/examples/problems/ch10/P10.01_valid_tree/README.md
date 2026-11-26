# P10.01 (E) — A valid node tree

Chapter 10, §10.2. Level: **Easy**.

**The situation.** After a reset in the middle of a save, the gateway must check that the node tree it loaded is still a binary search tree before it uses it for `list`.

**Your task.** Complete `is_bst`: return true if the tree in `pool`, starting at `root`, is a binary search tree with distinct IDs: every ID in the left subtree of a node is smaller than the node's ID, every ID in the right subtree larger. An empty tree (`root == NONE`) is valid. The links form a tree (no cycles); at most 255 nodes. No recursion.

**Example.** 50 with left child 30, and 30 with right child 60 → false: 60 is in the left subtree of 50, although it is larger than its parent 30.

**Hint.** comparing a node with its children is not enough; an in-order walk with an explicit stack (§10.3) must give strictly increasing IDs.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P10.01_valid_tree.c`. Try the problem first.
