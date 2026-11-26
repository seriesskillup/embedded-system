# Chapter 7 — lab sketch (XIAO SAMD21)

All three labs of Chapter 7, in one sketch. A menu on the Serial Monitor picks the lab.
Each file has one job:

| File | What it is | Read or change it? |
|---|---|---|
| `lab.ino` | the menu only | no need to read |
| `src/lab_7_1.c` … `src/lab_7_3.c` | the code of one lab each: the versions it compares and the measuring loop | read it to see what a lab does |
| `src/your_turn.c` | the "Your turn" tasks of all three labs | **the only file you change** |
| `pc/check_your_turn.c` | checks on the PC that your task functions give the right results | run it, no board needed |
| `src/lists.c`, `src/lists.h`, `src/contrast.c`, `src/contrast.h` | copies of the files in `..` (host-tested there) | no |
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
| 1 | Lab 7.1 | 32 timers: sorted array against a list; a doubly linked list (yours) | §7.2 | `src/lab_7_1.c` | < 1 s |
| 2 | Lab 7.2 | where is the link; one soil node in two lists (yours) | §7.3 | `src/lab_7_2.c` | < 1 s |
| 3 | Lab 7.3 | a pool against malloc; 10 minutes of simulated traffic; two pools (yours) | §7.4 | `src/lab_7_3.c` | a few s |

Cycle counts are the minimum and maximum of 100 runs, with the measurement overhead already subtracted.

## No board yet? Check your tasks on the PC

```sh
cd examples/ch07_lists/lab/pc
gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/lists.c -o check && ./check
```

It prints `correct` or `WRONG` (with a hint) for each task. At the start, every task is WRONG.

## After you change the chapter's C files

The Arduino IDE compiles only the files inside the sketch folder, so `src/` holds copies.
After you change a file in `..`, run `python3 examples/tools/sync_lab_src.py` (from the book folder),
or copy the files by hand.

*Status: the C files and the sketch compile with `arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ against a stub of
the Arduino API (no full Arduino build in this check); the PC check passes with the sample answers of the Lab Manual
(Rev-0/Lab-Manual/ch-7_lab-manual.md). Static RAM of the labs: about 3 KB of the 32 KB, plus the heap that Lab 7.3 uses for `malloc`. Not yet run on a board.*
