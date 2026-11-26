# Chapter 7 — Linked Lists and Memory Pools

| File / folder | Context | What it shows |
|---|---|---|
| `lists.h`, `lists.c` | host-test, target | §7.2 singly linked lists: reverse, merge with a dummy head, middle, the cycle test; §7.3 intrusive lists: `link_t`, `CONTAINER_OF`, the timer list sorted by deadline (insert, cancel, pop the due one), a FIFO queue with a tail pointer; §7.4 a fixed-block pool with a double-free check and a low-water mark; §7.4.1 a packet in a chain of blocks |
| `test_lists.c` | host-test | the list jobs, the timer list across the wrap of the clock, the FIFO, the pool (empty, double free, foreign pointer), chains (all or none) |
| `contrast.h`, `contrast.c`, `test_contrast.c` | host-test | reverse without the save, a sorted array of timers, a free without the check; prints the numbers of the design-choice tables |
| `lab/` | target | the three labs of the chapter (Lab Manual, Chapter 7) |
| `project_pool/` | host and target | the chapter project: the gateway's packet pool and receive queue (§7.8.3) |

The practice problems are in `../problems/ch07/`.

## Build and run

```
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_lists.c lists.c -o t && ./t
gcc -std=c17 -Wall -Wextra -fsanitize=address,undefined test_contrast.c contrast.c lists.c -o tc && ./tc
arm-none-eabi-gcc -std=c17 -mcpu=cortex-m0plus -mthumb -Os -fstack-usage -c lists.c
```

`./tc` prints the numbers of the book:

```
reverse without save: list of 3 becomes a list of 1
sorted array, 32 inserts + 16 cancels: 222 + 214 element moves (a list moves none)
double free without check: two allocations return the SAME block
double free with the check: refused
```

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Function | Flash | Stack |
|---|---|---|
| `list_reverse` / `list_merge` / `list_middle` / `list_has_cycle` | 20 B / 50 B / 20 B / 28 B | 0 / 16 B (the dummy node) / 0 / 0 |
| `timer_insert` / `timer_cancel` | 30 B / 28 B | 8 B / 0 |
| `pool_init` / `pool_alloc` / `pool_free` | 48 B / 48 B / 70 B | 0 / 0 / 12 B |
| `chain_alloc` / `chain_read` / `chain_free` | 102 B / 44 B / 22 B | 48 B / 0 / 0 |

RAM: a `soft_timer_t` is 12 bytes; the pool of 8 blocks of 32 bytes is 272 bytes.
