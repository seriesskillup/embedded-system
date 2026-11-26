# Art of Embedded C: Data Structures for Firmware (companion code)

Runnable code for *Art of Embedded C: Data Structures for Firmware* by Gazi M. Ehsan.
The book teaches the data structures that firmware uses every day, in C, in the form they take on a
small microcontroller, with every cost measured on a Seeed Studio XIAO SAMD21 (Arm Cortex-M0+).

## What is here

| Folder | Content |
|---|---|
| `examples/chNN_…/` | the C of each chapter, its host tests, the design-choice contrasts, the lab sketch (`lab/`) and the chapter projects (`project_…/`) |
| `examples/problems/chNN/` | the practice problems, one folder per problem, with its tests and a sample answer |
| `examples/libraries/AecBench/` | the bench kit: SysTick cycle counts, probe pins and a lab menu for the board |
| `examples/tools/` | scripts that check the problems and copy the tested C into the sketches |

Each folder has its own `README.md` with its build line and what the program prints.

## Quick start

On a PC, with GCC or Clang (C17):

```
cd examples/problems/ch05/P5.01_ring_buffer
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

On the board: install the Arduino IDE 2, the board package **Seeed SAMD Boards**, and copy
`examples/libraries/AecBench` into your Arduino `libraries` folder. Then run
`examples/ch00_bench_check`; the last line must say `bench check: OK`.

The book's Appendix A, *Toolchain and Host Setup*, gives the tools of each level, the build lines and a first check.

## The book and this code

The code keeps developing after the book is printed. `examples/README.md` lists every known
difference between a listing of the book and the code here.

Feedback and corrections: series.skillup@gmail.com
