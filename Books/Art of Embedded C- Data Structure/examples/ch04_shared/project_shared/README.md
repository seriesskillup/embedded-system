# Chapter 4 project — the gateway's shared data (reference solution)

The reference solution of §4.9.4. Two interrupts write, the main loop reads. The tick interrupt (1 ms) advances a
64-bit uptime in two words (§4.3). The radio interrupt, once per packet, adds the bytes to a counter that only it
writes (§4.2), updates a record of four counters (§4.4), and hands the newest good packet to the main loop through a
one-slot mailbox (§4.5). The main loop prints a `PKT` line per packet, a `REPORT` per period (the counts since the
last report, by differences), and answers `stat`, `clear`, `time`, `crit`, `busy <ms>` and `burst <ms>`.
No RTOS, no `malloc`, no `snprintf`. Chapter 5 replaces the bench's packet generator with the real receive path.

| Folder / file | Context | What it is |
|---|---|---|
| `gateway/gateway.ino` | target (XIAO SAMD21) | the sketch: one timer interrupt (1 ms) plays both interrupts: the tick, and 16 nodes that send a packet each per 5 s |
| `gateway/src/shd.c`, `shd.h` | host and target | the shared data, the reports, the console |
| `gateway/src/shared.*`, `shared_cfg.h` | copies | from `examples/ch04_shared` (`examples/tools/sync_lab_src.py`) |
| `gateway/src/io.h`, `io_xiao.cpp` | port / target only | a cycle count (SysTick and `millis()`), `Serial` (USB), a busy wait |
| `host/harness.c`, `io_fake.*` | host only | the tests: one per item of "What can go wrong" (§4.9.4); the fake interrupt runs between passes of the main loop or at every `PREEMPT()` point inside them |
| `host/irq_model.*` | copies | the model of one interrupt, from `examples/ch04_shared` |

## Build and run the host harness

```sh
cd examples/ch04_shared/project_shared/host
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src -I. harness.c io_fake.c \
    irq_model.c ../gateway/src/shd.c ../gateway/src/shared.c -o h && ./h
```

It prints:

```
shared data harness: 19 of 19 checks passed
sizeof(shd_t) = 168 bytes: written by the interrupts 68, by the main loop 100
```

(The sizes are those of a 64-bit PC; on the SAMD21, `shd_t` is 160 bytes.)

## On the bench

No wiring: the timer interrupt makes the packets. Upload `gateway/gateway.ino` (it needs the bench kit `AecBench` for
the timer interrupt), open the Serial Monitor at 115200 baud. Type `time`, `stat`, `clear`, `burst 2000`,
`busy 500`, `crit`. Optional: a logic analyzer on D9 (the main loop) and D10 (the timer interrupt).

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Item | Value |
|---|---|
| RAM: `shd_t` | 160 bytes: written by the interrupts 68 (time 8, counter 4, record 16, mailbox 40), by the main loop 92 |
| Flash | `shd.c` 1.6 KB, `shared.c` 0.2 KB |
| Stack | main loop: `shd_poll` 224 bytes (two 160-byte line buffers share it) + `put_u64` 56; interrupt: `shd_rx_isr` 24 + `mail_isr_put` 16 + `memcpy` |
| Interrupts off | the copy of the record: 4 `ldr` + 4 `str` + `msr` (Lab 4.3 measures it; `crit` prints the longest) |

*Status: the host harness passes with the sanitizers; `shd.c`, `shared.c` and the sketch compile with
`arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ (the sketch against a stub of the Arduino API; `io_xiao.cpp` needs the
Arduino SAMD core for a full build). Not yet run on a board.*
