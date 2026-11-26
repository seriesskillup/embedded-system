# Chapter 6 — lab sketch (XIAO SAMD21)

All three labs of Chapter 6, in one sketch. A menu on the Serial Monitor picks the lab.
Each file has one job:

| File | What it is | Read or change it? |
|---|---|---|
| `lab.ino` | the menu only | no need to read |
| `src/lab_6_1.c` … `src/lab_6_3.c` | the code of one lab each: the versions it compares and the measuring loop | read it to see what a lab does |
| `src/your_turn.c` | the "Your turn" tasks of all three labs | **the only file you change** |
| `pc/check_your_turn.c` | checks on the PC that your task functions give the right results | run it, no board needed |
| `src/stacks.c`, `src/stacks.h`, `src/contrast.c`, `src/contrast.h` | copies of the files in `..` (host-tested there) | no |
| `src/stack_paint.c`, `src/stack_paint.h` | stack painting (§6.4), as in Chapter 10 | no |
| `src/labs.h`, `src/your_turn.h` | prototypes and the types of the tasks | read `your_turn.h` |

The measuring (SysTick cycles, probe pins) and the printing are in the bench kit `examples/libraries/AecBench`.

## Before the first lab

1. The bench kit is installed once for all chapters (Lab Manual, Setting Up the Bench): `examples/libraries/AecBench` in the `libraries` folder of your Arduino sketchbook.
2. Board: **Seeeduino XIAO** (the XIAO SAMD21). Open `lab.ino`, upload.
3. *Tools → Serial Monitor*, 115200 baud. Type the number of a lab and press Enter.

No wiring is needed. Probe A (D9) is high during every measured section, if you want to see it on a logic analyzer.

## The menu

| Key | Lab ID | Lab | Section | File | Time |
|---|---|---|---|---|---|
| 1 | Lab 6.1 | the undo stack: refuse or forget; undo and redo (yours) | §6.2 | `src/lab_6_1.c` | < 1 s |
| 2 | Lab 6.2 | the worst case and a typical case; the backward jump (yours) | §6.3 | `src/lab_6_2.c` | < 1 s |
| 3 | Lab 6.3 | a tree that is too deep, by stack painting; the depth of a tree (yours) | §6.4 | `src/lab_6_3.c` | < 1 s |

Cycle counts are the minimum and maximum of 100 runs, with the measurement overhead already subtracted.

## No board yet? Check your tasks on the PC

```sh
cd examples/ch06_stacks/lab/pc
gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/stacks.c -o check && ./check
```

It prints `correct` or `WRONG` (with a hint) for each task. At the start, Labs 6.1 and 6.3 are WRONG; the task of Lab 6.2 starts as the forward search, which gives the right waits slowly: your task there is to make it fast, and only the board shows the time.

## After you change the chapter's C files

The Arduino IDE compiles only the files inside the sketch folder, so `src/` holds copies.
After you change a file in `..`, run `python3 examples/tools/sync_lab_src.py` (from the book folder),
or copy the files by hand.

*Status: the C files and the sketch compile with `arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ against a stub of
the Arduino API (no full Arduino build in this check); the PC check passes with the sample answers of the Lab Manual
(Rev-0/Lab-Manual/ch-6_lab-manual.md). Static RAM of the labs: about 4.3 KB of the 32 KB; Lab 6.3 paints 6 KB of the free stack. Not yet run on a board.*
