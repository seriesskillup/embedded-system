# Chapter 4 — lab sketch (XIAO SAMD21)

All four labs of Chapter 4, in one sketch. A menu on the Serial Monitor picks the lab.
Each file has one job:

| File | What it is | Read or change it? |
|---|---|---|
| `lab.ino` | the menu only | no need to read |
| `src/lab_4_1.c` … `src/lab_4_4.c` | the code of one lab each: the versions it compares and the measuring loop | read it to see what a lab does |
| `src/your_turn.c` | the "Your turn" tasks of all four labs | **the only file you change** |
| `pc/check_your_turn.c` | checks on the PC that your task functions give the right results | run it, no board needed |
| `src/shared.*`, `src/shared_cfg.h`, `src/contrast.*` | copies of the files in `..` (host-tested there) | no |
| `pc/irq_model.*` | copies: the model of one interrupt for the PC check | no |
| `src/labs.h`, `src/your_turn.h` | prototypes and the types of the tasks | read `your_turn.h` |

The timer interrupt (TC3), the measuring (SysTick cycles, probe pins) and the printing are in the bench kit
`examples/libraries/AecBench`.

## Before the first lab

1. The bench kit is installed once for all chapters (Lab Manual, Setting Up the Bench): `examples/libraries/AecBench` in the `libraries` folder of your Arduino sketchbook.
2. Board: **Seeeduino XIAO** (the XIAO SAMD21). Open `lab.ino`, upload.
3. *Tools → Serial Monitor*, 115200 baud. Type the number of a lab and press Enter.

No wiring is needed. Probe A (D9) is high during every measured section, if you want to see it on a logic analyzer.

## The menu

| Key | Lab ID | Lab | Section | File | Time |
|---|---|---|---|---|---|
| 1 | Lab 4.1 | a count with two writers, and with one; a 16-bit counter (yours) | §4.2 | `src/lab_4_1.c` | 4 s |
| 2 | Lab 4.2 | a torn 64-bit read; extend a 32-bit clock (yours) | §4.3 | `src/lab_4_2.c` | 1 s |
| 3 | Lab 4.3 | a record copied while it changes; copy until two copies agree (yours) | §4.4 | `src/lab_4_3.c` | 1 s |
| 4 | Lab 4.4 | a flag the compiler reads once; the cost of `volatile`; a two-slot mailbox (yours) | §4.5 | `src/lab_4_4.c` | 2 s |

Cycle counts are the minimum and maximum of 100 runs, with the measurement overhead already subtracted.

## No board yet? Check your tasks on the PC

```sh
cd examples/ch04_shared/lab/pc
gcc -std=c17 -Wall -I../src -I. check_your_turn.c ../src/your_turn.c ../src/shared.c irq_model.c -o check && ./check
```

At the start it prints WRONG for the tasks of Labs 4.1, 4.2 and 4.4. The task of Lab 4.3 starts as one plain copy:
its result is right on the PC, where no interrupt cuts it; only the board shows whether it survives a real one.
