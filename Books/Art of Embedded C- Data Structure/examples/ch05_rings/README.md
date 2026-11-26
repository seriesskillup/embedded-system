# Chapter 5 — Ring Buffers and Queues

| File / folder | Context | What it shows |
|---|---|---|
| `rings.h`, `rings.c` | host-test, target | §5.1.2 `time_before` (wrap-safe); §5.2 the byte ring between one interrupt and the main loop (free-running counters, a compiler barrier); §5.3 a ring of records with a full policy, drop the new one or overwrite the oldest (a critical section), and the newest k; §5.4 the ring with C11 release and acquire, and blocks with one publish; §5.5 ping-pong: two halves, an overrun counter |
| `test_rings.c` | host-test | full and empty, FIFO order over 100 000 random operations across the 2³² wrap; both log policies; the blocks; the ping-pong flags with one late release |
| `contrast.h`, `contrast.c`, `test_contrast.c` | host-test | a ring with a shared count, a ring with one slot empty, an overwrite without the critical section, a shared-count queue between two threads, one buffer against ping-pong; prints the numbers of the design-choice tables |
| `lab/` | target | the four labs of the chapter (Lab Manual, Chapter 5) |
| `project_rx/` | host and target | the chapter project: the gateway's receive path, first half (§7.8.1) |

The practice problems are in `../problems/ch05/`.

## Build and run

```
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_rings.c rings.c -o t && ./t
gcc -std=c17 -Wall -Wextra -O2 -pthread test_contrast.c contrast.c rings.c -o tc && ./tc
arm-none-eabi-gcc -std=c17 -mcpu=cortex-m0plus -mthumb -Os -fstack-usage -c rings.c
```

`./tc` prints the numbers of the book (the two-thread line changes from run to run):

```
5.2 shared count: bytes in the ring 2, count says 1
5.2 shared count after 10 such interrupts: bytes in the ring 2, count says 0
5.2 capacity of 64 slots: one slot empty 63, free-running counters 64
5.3 100 events, 16 slots: drop-new keeps 0..15 (lost 84), overwrite keeps 84..99 (lost 84)
5.3 overwrite without a critical section: get returns 116 (want 100), next 101; 15 records in the log, rd moved back by the main loop
5.3 with the critical section: get returns 100, next 101
5.4 shared-count queue, two threads, 2000000 items: 28449 out of order or lost; count 41, head-tail 53
5.4 release/acquire ring, two threads, 2000000 items: 0 errors
5.5 100 blocks, the CPU starts 20 bytes late: one buffer 100 mixed; ping-pong 0 mixed, 0 overruns
```

The shared-count queue races on purpose, so `test_contrast.c` is built without the sanitizer.

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Function | Flash | Stack |
|---|---|---|
| `rb_put` / `rb_get` (compiler barrier) | 30 B / 30 B | 8 B / 8 B |
| `ev_put` / `ev_get` / `ev_newest` (with the PRIMASK critical section of `rings_cfg.h`) | 78 B / 50 B / 68 B | 20 B / 20 B / 32 B |
| `sq_put` / `sq_get` (release and acquire: two `DMB` each) | 38 B / 38 B | 8 B / 8 B |
| `sq_put_block` / `sq_get_block` | 50 B / 48 B | 20 B / 16 B |
| `pp_dma_half_done` / `pp_take` / `pp_release` | 36 B / 42 B / 24 B | 8 B / 16 B / 8 B |

RAM: the byte ring of 64 slots is 72 bytes; the log of 16 records is 144 bytes.
