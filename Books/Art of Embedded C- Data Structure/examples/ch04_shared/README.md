# Chapter 4 — Data Shared with an Interrupt

| File / folder | Context | What it shows |
|---|---|---|
| `shared.h`, `shared.c` | host-test, target | §4.2 a counter with one writer and `cnt_since` (differences, right across 2³²); §4.3 a 64-bit time in two words, `ms64_read` (hi, lo, hi again); §4.4 a record of four counters copied in a critical section; §4.5 a mailbox: data, a compiler barrier, then the `volatile` flag |
| `shared_cfg.h` | host-test, target | `CRIT_ENTER`/`CRIT_EXIT` (save PRIMASK, `cpsid i`, restore), `COMPILER_BARRIER`, `PREEMPT` (empty on the target) |
| `irq_model.h`, `irq_model.c` | host-test | one core with one interrupt: the interrupt runs at a chosen `PREEMPT()` point, or waits while PRIMASK is set and runs at the end of the critical section |
| `test_shared.c` | host-test | the interrupt at every point of every read and copy; the counter and the time across their wraps; a nested critical section |
| `contrast.h`, `contrast.c`, `test_contrast.c` | host-test | take-and-reset (two writers), both contexts incrementing, a 64-bit read in two loads, a copy with no protection, the sequence counter, a wait loop on a flag that is not `volatile`; prints the numbers of the design-choice tables |
| `lab/` | target | the four labs of the chapter (Lab Manual, Chapter 4) |
| `project_shared/` | host and target | the chapter project: the gateway's shared data (§4.9.4) |

The practice problems are in `../problems/ch04/`.

## Build and run

```
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_shared.c shared.c irq_model.c -o t && ./t
gcc -std=c17 -Wall -Wextra -O2 -pthread test_contrast.c contrast.c shared.c irq_model.c -o tc && ./tc
arm-none-eabi-gcc -std=c17 -mcpu=cortex-m0plus -mthumb -Os -fstack-usage -c shared.c contrast.c
```

`./tc` prints the numbers of the book:

```
4.2 counted by the interrupt 858: take-and-reset reports 715 (lost 143), one writer reports 858 (lost 0)
4.2 trace: took 41, the interrupt counted packet 42, count after the reset 0
4.2 take-and-reset in a critical section: counted 858, reports 858
4.2 both increment: main 1000 + interrupt 715 = 1715, count says 1429
4.3 128 reads across the wrap: plain lo-then-hi 2 torn (4294967296 ms ahead = 49.7 days), critical section 0, hi-lo-hi 0
4.3 trace: hi:lo = 0:0xFFFFFFFF, a tick between the loads: read 0x1ffffffff
4.4 1000 copies, an interrupt every 4 points: no protection 750 inconsistent, critical section 0, sequence counter 0 (1000 retries)
4.5 wait for a flag set after 2 ms (-O2): volatile stops after some passes; plain returns 2000000000 (it never saw the flag)
```

The last line needs `-O2` (or `-Os`): it shows what the compiler does with a flag that is not `volatile`.

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Function | Flash | Stack | Instructions that matter |
|---|---|---|---|
| `cnt_since` | 10 B | 0 | one `ldr` of the counter |
| `ms64_isr_tick` / `ms64_read` | 18 B / 14 B | 0 / 0 | the read loop is `ldr hi; ldr lo; ldr hi; cmp; bne` |
| `rxstat_isr_packet` / `rxstat_copy` | 28 B / 28 B | 8 B / 0 | interrupts are off for 4 `ldr` + 4 `str` + `msr` |
| `mail_isr_put` / `mail_take` | 44 B / 36 B | 16 B / 16 B | the flag is one `strb` after the `memcpy` |
| `rxseq_copy` (contrast) | 42 B | 12 B | no critical section; retries |

RAM: `ms64_t` 8 bytes, `rxstat_t` 16, `mail_t` 40 (32 data, length, flag, the lost count).
