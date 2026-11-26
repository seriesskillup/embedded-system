# Chapter 2 — lab sketch (XIAO SAMD21)

All four labs of Chapter 2, in one sketch. A menu on the Serial Monitor picks the lab.
Each file has one job:

| File | What it is | Read or change it? |
|---|---|---|
| `lab.ino` | the menu only | no need to read |
| `src/lab_2_1.c` … `src/lab_2_4.c` | the code of one lab each: the versions it compares and the measuring loop | read it to see what a lab does |
| `src/your_turn.c` | the "Your turn" tasks of all four labs | **the only file you change** |
| `pc/check_your_turn.c` | checks on the PC that your task functions give the right results | run it, no board needed |
| `src/bits.c`, `src/bits.h`, `src/contrast.c`, `src/contrast.h` | copies of the files in `..` (host-tested there) | no |
| `src/bits_cfg.h` | the critical section of `bits.c` on the board (PRIMASK) | no |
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
| 1 | Lab 2.1 | popcount three ways; the position of the lowest bit; a nibble table (yours) | §2.2 | `src/lab_2_1.c` | < 1 s |
| 2 | Lab 2.2 | the duplicate window: usual, repeat, worst case, a list; the missing numbers (yours) | §2.3 | `src/lab_2_2.c` | < 1 s |
| 3 | Lab 2.3 | a lost event, caught; take some events atomically (yours) | §2.4 | `src/lab_2_3.c` | about 6 s |
| 4 | Lab 2.4 | every subset of 4 to 16 loads; the Gray-code order (yours) | §2.5 | `src/lab_2_4.c` | about 1 s |

Lab 2.3 uses the bench kit's timer interrupt (TC3) to post events: no wiring is needed.
Cycle counts are the minimum and maximum of 100 runs, with the measurement overhead already subtracted.

## No board yet? Check your tasks on the PC

```sh
cd examples/ch02_bits/lab/pc
gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/bits.c -o check && ./check
```

It prints `correct` or `WRONG` (with a hint) for each task. At the start, Labs 2.1, 2.2 and 2.4 are WRONG. The task of Lab 2.3 starts with the right result but a race: only the board shows the lost events.

## After you change the chapter's C files

The Arduino IDE compiles only the files inside the sketch folder, so `src/` holds copies.
After you change a file in `..`, run `python3 examples/tools/sync_lab_src.py` (from the book folder),
or copy the files by hand.

*Status: the C files and the sketch compile with `arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ against a stub of
the Arduino API (no full Arduino build in this check); the PC check passes with the sample answers of the Lab Manual
(Rev-0/Lab-Manual/ch-2_lab-manual.md). Static RAM of the labs: under 1 KB of the 32 KB. Not yet run on a board.*
