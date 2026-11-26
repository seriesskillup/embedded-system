# Chapter 11 — Trees for Statistics

| File / folder | Context | What it shows |
|---|---|---|
| `stats.h`, `stats.c` | host-test, target | §11.1.3 a percentile from a histogram; §11.2 a Fenwick tree (update, running total, find a rank); §11.3 a bottom-up segment tree of the minimum (set, the minimum of a range, build) |
| `test_stats.c` | host-test | the examples of Figure 11.2 and Tables 11.3, 11.5, 11.6, 11.8; the Fenwick tree and the segment tree against a direct computation |
| `contrast.h`, `contrast.c`, `test_contrast.c` | host-test | the prefix-sum array under updates, the histogram walk, the rescan of a ring; prints the numbers of the design-choice tables |
| `lab/` | target | the two labs of the chapter (Lab Manual, Chapter 11) |
| `project_stats/` | host and target | the chapter project: the field statistics and the irrigation alarm (§12.8.2) |

The practice problems are in `../problems/ch11/`.

## Build and run

```
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_stats.c stats.c -o t && ./t
gcc -std=c17 -O2 -Wall -Wextra test_contrast.c contrast.c stats.c -o tc && ./tc
arm-none-eabi-gcc -std=c17 -mcpu=cortex-m0plus -mthumb -Os -fstack-usage -c stats.c
```

`./tc` prints the numbers of the book:

```
64 bins, 1000 updates: prefix array 33.2 writes per update (worst 64); Fenwick 4.11 (worst 7); histogram 1
16 nodes, 1000 packets: histogram walk reads 16.2 bins for the 10th percentile, 29.6 for the median (worst 35); Fenwick find 7 reads
the driest of the last 60 of 64 minutes, 1000 minutes: rescan 60 reads per question; segment tree 5.9 reads (worst 9), 7 writes per minute
```

## Measured (GCC 13.2, `-Os`, XIAO SAMD21 / Cortex-M0+)

| Function | Flash | Stack |
|---|---|---|
| `hist_percentile` | 56 B | a few registers |
| `fen_add` / `fen_prefix` / `fen_find` | 28 B / 22 B / 38 B | a few registers |
| `seg_set` / `seg_min` / `seg_build` | 36 B / 70 B / 50 B | a few registers |

RAM: a Fenwick tree of 64 bins of 32-bit counters, 260 bytes; a segment tree of 64 leaves of 16 bits, 256 bytes.
