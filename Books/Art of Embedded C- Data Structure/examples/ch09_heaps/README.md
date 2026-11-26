# Chapter 9 — Heaps and Timer Wheels

| File / folder | Context | What it shows |
|---|---|---|
| `heap.h`, `heap.c` | host-test, target | §9.2 a timer heap with a wrap-safe comparison, heapify, top-k; §9.3 the heap with a position table (start, pop, cancel, restart by id); §9.4 a timer wheel of 8 slots |
| `test_heap.c` | host-test | heap order across the 2^32 wrap; the example of Figure 9.3 and Table 9.5; top-k against a sort; the position table against a plain list (random start, restart, cancel, pop); wheel firing times |
| `contrast.h`, `contrast.c`, `test_contrast.c` | host-test | the sorted-array timer queue, the counting heap, the cancel by search; prints the numbers of the design-choice tables |
| `lab/` | target | the three labs of the chapter (Lab Manual, Chapter 9) |
| `project_timers/` | host and target | the chapter project: the gateway's timer service (§9.8.2) |

The practice problems are in `../problems/ch09/`.

## Build and run

```
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_heap.c heap.c -o t && ./t
gcc -std=c17 -O2 -Wall -Wextra -fsanitize=address,undefined test_contrast.c contrast.c heap.c -o tc && ./tc
arm-none-eabi-gcc -std=c17 -mcpu=cortex-m0plus -mthumb -Os -fstack-usage -c heap.c
```

`./tc` prints the numbers of the book:

```
32 timers: sorted array 7.8 moves per push, 15.5 per pop; heap 0.94 swaps per push, 2.59 per pop; worst single op: array 31, heap 5
cancel 1 of 32 timers: search 16.4 compares on average, 32 worst; with pos[]: 0 compares, 1 read; then 0.80 swaps to repair (both)
timer wheel, 8 slots, 32 timers of 1..200 ticks: 1.97 entries visited per tick on average, 6 worst
```

## Measured (GCC 13.2, `-Os`, XIAO SAMD21 / Cortex-M0+)

| Function | Flash | Stack |
|---|---|---|
| `heap_push` / `heap_pop` (+ `sift_down` 96 B) / `heapify` | 100 B / 46 B / 32 B | 40 B / 24 B / 16 B |
| `iheap_start` / `iheap_pop` / `iheap_cancel` (+ `remove_at` 172 B, `up_pos` 74 B) / `iheap_init` | 68 B / 32 B / 28 B / 24 B | 24 B / 16 B / 8 B / 8 B |
| `wheel_add` / `wheel_tick` | 60 B / 90 B | 16 B / 32 B |
| `topk_add` | 138 B | 20 B |

RAM: the heap of 32 timers 260 bytes; the position table 32 bytes; the wheel 32 entries of 4 bytes + 8 slot heads + 5.
