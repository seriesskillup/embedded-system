# Chapter 12 — lab sketch (XIAO SAMD21)

All three labs of Chapter 12, in one sketch. A menu on the Serial Monitor picks the lab.

| File | What it is | Read or change it? |
|---|---|---|
| `lab.ino` | the menu only | no need to read |
| `src/lab_12_1.c` … `src/lab_12_3.c` | the code of one lab each | read it to see what a lab does |
| `src/your_turn.c` | the "Your turn" tasks of all three labs | **the only file you change** |
| `pc/check_your_turn.c` | checks on the PC that your task functions give the right results | run it, no board needed |
| `src/graphs.*`, `src/contrast.*`, `src/hashcrc.*`, `src/crc16_table.c` | copies of the files in `..` (host-tested there) | no |
| `src/labs.h`, `src/your_turn.h` | prototypes | read `your_turn.h` |

## Before the first lab

1. The bench kit is installed once for all chapters (Lab Manual, Setting Up the Bench): `examples/libraries/AecBench`.
2. Board: **Seeeduino XIAO** (the XIAO SAMD21). Open `lab.ino`, upload.
3. *Tools → Serial Monitor*, 115200 baud. Type the number of a lab and press Enter.

No wiring is needed.

## The menu

| Key | Lab ID | Lab | Section | File | Time |
|---|---|---|---|---|---|
| 1 | Lab 12.1 | the mesh in bits, in bytes, in rows; a walk over IDs; one-way reports (yours) | §12.2 | `src/lab_12_1.c` | < 1 s |
| 2 | Lab 12.2 | groups that join; balance; the set of a group (yours) | §12.3 | `src/lab_12_2.c` | < 1 s |
| 3 | Lab 12.3 | three ways to reach every node; the depth of a tree (yours) | §12.4 | `src/lab_12_3.c` | < 1 s |

## No board yet? Check your tasks on the PC

```sh
cd examples/ch12_graphs/lab/pc
gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/graphs.c -o check && ./check
```

At the start it prints WRONG for all three tasks.
