# Chapter 10 — lab sketch (XIAO SAMD21)

All three labs of Chapter 10, in one sketch. A menu on the Serial Monitor picks the lab.
Each file has one job:

| File | What it is | Read or change it? |
|---|---|---|
| `lab.ino` | the menu only | no need to read |
| `src/lab_10_1.c` … `src/lab_10_3.c` | the code of one lab each: the versions it compares and the measuring loop | read it to see what a lab does |
| `src/your_turn.c` | the "Your turn" tasks of all three labs | **the only file you change** |
| `pc/check_your_turn.c` | checks on the PC that your task functions give the right results | run it, no board needed |
| `src/lab_io.cpp` | reads a byte from the Serial Monitor, and the free stack, for the C files | no |
| `src/stack_paint.c`, `src/stack_paint.h` | stack painting (Chapter 6), for Lab 10.2 | no |
| `src/bst.c`, `src/bst.h`, `src/contrast.c`, `src/contrast.h` | copies of the files in `..` (host-tested there) | no |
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
| 1 | Lab 10.1 | the height of three trees of 200 IDs (increasing order, random order, balanced) and the cycles of one search; your smallest and largest ID | §10.2 | `src/lab_10_1.c` | < 1 s |
| 2 | Lab 10.2 | the stack and the time of a recursive walk and of the loop, on a chain and on a balanced tree of 255 keys; your walk from the largest key | §10.3 | `src/lab_10_2.c` | < 1 s |
| 3 | Lab 10.3 | the trie of the console's nine commands: fixed inputs, then words you type; your shortest forms | §10.4 | `src/lab_10_3.c` | as long as you type (an empty line ends it) |

Cycle counts are the minimum and maximum of 100 runs, with the measurement overhead already subtracted.

## No board yet? Check your tasks on the PC

```sh
cd examples/ch10_trees/lab/pc
gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/bst.c -o check && ./check
```

It prints `correct` or `WRONG` (with a hint) for each task. At the start, every task is WRONG.

## After you change the chapter's C files

The Arduino IDE compiles only the files inside the sketch folder, so `src/` holds copies.
After you change a file in `..`, run `python3 examples/tools/sync_lab_src.py` (from the book folder),
or copy the files by hand.

*Status: the C files and the sketch compile with `arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ against a stub of
the Arduino API (no full Arduino build in this check); Labs 10.1 and 10.3 were run on the PC with a stub of the bench kit,
and the PC check passes with the sample answers of the Lab Manual. Static RAM of the labs: about 8 KB of the 32 KB, most
of it the three trees of Lab 10.1, shared with Lab 10.2; the recursive walk of the chain in Lab 10.2 needs about 10 KB
of free stack and is skipped, with a message, if less is free. Not yet run on a board.*
