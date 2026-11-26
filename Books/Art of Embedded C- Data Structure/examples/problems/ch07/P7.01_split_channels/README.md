# P7.01 (M) — Split a packet list into two channels

Chapter 7, §7.2. Level: **Medium**.

**The situation.** The gateway's receive queue holds packets of two radio channels that send in turns: the 1st, 3rd, 5th … packet in the list comes from channel A, the 2nd, 4th … from channel B. The packets are in a singly linked list. Before storage, the firmware must reorder the list: all packets of channel A first, then all of channel B, each group in its original order. It must not copy packets and must not use another array: only the links change.

**Your task.** Complete `list_split_ab` and return the new head. The list can be empty or have one packet.

**Example.** keys `1 → 2 → 3 → 4 → 5` → `1 → 3 → 5 → 2 → 4`.

**Hint.** Build two lists as you go (a tail pointer for each, or two dummy heads, §7.2), then join the tail of A to the head of B. Save, rewire, advance.

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P7.01_split_channels.c`. Try the problem first.
