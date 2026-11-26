# Chapter 3 — lab sketch (XIAO SAMD21)

All three labs of Chapter 3, in one sketch. A menu on the Serial Monitor picks the lab.
Each file has one job:

| File | What it is | Read or change it? |
|---|---|---|
| `lab.ino` | the menu only | no need to read |
| `src/lab_3_1.c` … `src/lab_3_3.c` | the code of one lab each: the versions it compares and the measuring loop | read it to see what a lab does |
| `src/your_turn.c` | the "Your turn" tasks of all three labs, one function each | **the only file you change** |
| `pc/check_your_turn.c` | checks on the PC that your task functions give the right results | run it, no board needed |
| `src/arrays.c`, `src/arrays.h`, `src/contrast.c`, `src/contrast.h`, `src/ntc_table.c`, `src/ntc_float.c`, `src/ntc_float.h`, `src/ntc_pow2_table.h`, `src/ntc_datasheet.c`, `src/ntc_datasheet.h` | copies of the files in `..` (host-tested there); `ntc_datasheet.c` is used only by the PC check | no |
| `src/labs.h`, `src/your_turn.h` | prototypes | no |

The measuring (SysTick cycles, probe pins) and the printing are in the bench kit `examples/libraries/AecBench`.

## Before the first lab

1. The bench kit is installed once for all chapters (Lab Manual, Setting Up the Bench): `examples/libraries/AecBench` in the `libraries` folder of your Arduino sketchbook.
2. Board: **Seeeduino XIAO** (the XIAO SAMD21). Open `lab.ino`, upload.
3. *Tools → Serial Monitor*, 115200 baud. Type the number of a lab and press Enter.

## Wiring

No wiring is needed. Probe A (D9) is high during every measured section, if you want to see it on a logic analyzer.

## The menu

| Key | Lab ID | Lab | Section | File | Time |
|---|---|---|---|---|---|
| 1 | Lab 3.1 | write index vs erase-by-shift; drop repeats (yours) | §3.2 | `src/lab_3_1.c` | about 1 s |
| 2 | Lab 3.2 | query time and range length; 16-bit totals (yours) | §3.3 | `src/lab_3_2.c` | < 1 s |
| 3 | Lab 3.3 | table vs float; no search, no division (yours) | §3.4 | `src/lab_3_3.c` | about 3 s |

Cycle counts are the minimum and maximum of 100 runs, with the measurement overhead already subtracted.
Lab 3.1 prints microseconds (best of 5 runs), because the shift version can take longer than 1 ms.

Lab 3.3 has a build switch for the flash column: `NTC_FLOAT` at the top of `src/lab_3_3.c`.

## No board yet? Check your tasks on the PC

```sh
cd examples/ch03_arrays/lab/pc
gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/arrays.c ../src/ntc_table.c ../src/ntc_datasheet.c -lm -o check && ./check
```

It prints `correct` or `WRONG` (with a hint) for each task. At the start, Labs 3.1 and 3.2 are WRONG:
their functions start as simple, wrong versions. Lab 3.3 starts as a copy of the chapter's code,
so it is correct; your task there is to make it faster, and the board shows it.

## After you change the chapter's C files

The Arduino IDE compiles only the files inside the sketch folder, so `src/` holds copies.
After you change a file in `..`, run `python3 examples/tools/sync_lab_src.py` (from the book folder),
or copy the files by hand.

*Status: compiled with `arm-none-eabi-gcc`/`g++` 13.2 against the Arduino SAMD core 1.8.9 (SAMD21G18A);
the PC check passes with the sample answers of the Lab Manual (Rev-0/Lab-Manual/ch-3_lab-manual.md). Not yet run on a board.*
