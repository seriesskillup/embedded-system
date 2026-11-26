# Chapter 1 — lab sketch (XIAO SAMD21)

All three labs of Chapter 1, in one sketch. A menu on the Serial Monitor picks the lab.

| File | What it is | Read or change it? |
|---|---|---|
| `lab.ino` | the menu only | no need to read |
| `src/lab_1_1.c` … `src/lab_1_3.c` | the code of one lab each | read it to see what a lab does |
| `src/your_turn.c` | the "Your turn" tasks of all three labs | **the only file you change** |
| `pc/check_your_turn.c` | checks on the PC that your task functions give the right results | run it, no board needed |
| `src/costs.*`, `src/contrast.*` | copies of the files in `..` (host-tested there) | no |
| `src/labs.h`, `src/your_turn.h` | prototypes | read `your_turn.h` |

## Before the first lab

1. The bench kit is installed once for all chapters (Lab Manual, Setting Up the Bench): `examples/libraries/AecBench`.
2. Board: **Seeeduino XIAO** (the XIAO SAMD21). Open `lab.ino`, upload.
3. *Tools → Serial Monitor*, 115200 baud. Type the number of a lab and press Enter.

## The menu

| Key | Lab ID | Lab | Section | File | Time |
|---|---|---|---|---|---|
| 1 | Lab 1.1 | how a search grows; find the key in O(log n) (yours) | §1.2 | `src/lab_1_1.c` | < 1 s |
| 2 | Lab 1.2 | a heap that fragments, a pool that does not; the free blocks (yours) | §1.3 | `src/lab_1_2.c` | about 1 s |
| 3 | Lab 1.3 | layout, and tables in flash; the size of a struct (yours) | §1.4, §1.5 | `src/lab_1_3.c` | < 1 s |

## No board yet? Check your tasks on the PC

```sh
cd examples/ch01_cost/lab/pc
gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/costs.c -o check && ./check
```
