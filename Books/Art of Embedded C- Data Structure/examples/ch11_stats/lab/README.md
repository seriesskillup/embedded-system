# Chapter 11 — lab sketch (XIAO SAMD21)

Both labs of Chapter 11, in one sketch. A menu on the Serial Monitor picks the lab.
Each file has one job:

| File | What it is | Read or change it? |
|---|---|---|
| `lab.ino` | the menu only | no need to read |
| `src/lab_11_1.c`, `src/lab_11_2.c` | the code of one lab each: the versions it compares and the measuring loop | read it to see what a lab does |
| `src/your_turn.c` | the "Your turn" tasks of both labs | **the only file you change** |
| `pc/check_your_turn.c` | checks on the PC that your task functions give the right results | run it, no board needed |
| `src/lab_io.cpp` | keeps the sketch's C++ unit | no |
| `src/stats.c`, `src/stats.h`, `src/contrast.c`, `src/contrast.h` | copies of the files in `..` (host-tested there) | no |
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
| 1 | Lab 11.1 | a percentile of 16 nodes in 64 bins after 1000 packets, Fenwick tree and plain histogram; your percentile | §11.2 | `src/lab_11_1.c` | < 1 s |
| 2 | Lab 11.2 | the driest reading of the last 60 (and 15) of 64 minutes, segment tree and rescan; your window | §11.3 | `src/lab_11_2.c` | < 1 s |

Cycle counts are the minimum and maximum of 100 runs, with the measurement overhead already subtracted.

## No board yet? Check your tasks on the PC

```sh
cd examples/ch11_stats/lab/pc
gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/stats.c -o check && ./check
```

It prints `correct` or `WRONG` (with a hint) for each task. At the start, every task is WRONG.

## After you change the chapter's C files

The Arduino IDE compiles only the files inside the sketch folder, so `src/` holds copies.
After you change a file in `..`, run `python3 examples/tools/sync_lab_src.py` (from the book folder),
or copy the files by hand.

*Status: the C files and the sketch compile with `arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ against a stub of
the Arduino API (no full Arduino build in this check); both labs were run on the PC with a stub of the bench kit, and
the PC check passes with the sample answers of the Lab Manual. Not yet run on a board.*
