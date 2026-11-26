# Chapter 5 project — the gateway's receive path, first half (reference solution)

The reference solution of §7.8.1. The receive interrupt puts each byte from the radio module into a ring of 64
entries (§5.2); an entry is 16 bits: the byte, a mark when a pause of more than 3 ms came before it (a new packet
starts), and a mark when bytes were lost just before it. The main loop takes the bytes out, cuts them into packets
(the length byte gives the end) and writes one `PKT <len> <hex>` line per packet. An event log of 16 records keeps
the newest events; the interrupt and the main loop both write it, so it overwrites the oldest record inside a short
critical section (§5.3). The console: `busy <ms>` (slow work: the main loop stays away), `log`, `stat`.
No RTOS, no `malloc`. Chapter 7 continues this path with a packet pool and a receive queue.

| Folder / file | Context | What it is |
|---|---|---|
| `gateway/gateway.ino` | target (XIAO SAMD21) | the sketch: the timer interrupt that plays the receive interrupt, `rxp_poll` in the main loop |
| `gateway/src/rxp.c`, `rxp.h` | host and target | the ring of 16-bit entries, the packets, the event log, the console |
| `gateway/src/rings.*` | copies | from `examples/ch05_rings` (`examples/tools/sync_lab_src.py`) |
| `gateway/src/rings_cfg.h` | both | the critical section on the target (PRIMASK); empty on the PC |
| `gateway/src/io.h`, `io_xiao.cpp` | port / target only | `millis()`, `Serial` (USB), the LED, a busy wait |
| `host/harness.c`, `io_fake.*` | host only | the tests: one per item of "What can go wrong" (§7.8.1); a fake interrupt delivers one byte per 87 µs |
| `pc/field.py` | PC | plays the radio module and 16 soil nodes (needs pyserial); `--burst` sends all 16 at once |

## Build and run the host harness

```sh
cd examples/ch05_rings/project_rx/host
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
    ../gateway/src/rxp.c ../gateway/src/rings.c -o h && ./h
```

It prints:

```
busy 30 twice in a stream of 30 packets: 24 forwarded, 132 bytes dropped, 2 cut
20 000 packets: 19098 forwarded, 630 cut by a hole, 9089 bytes dropped while the main loop was busy, ring max 64 of 64
receive path harness: 11 of 11 checks passed
sizeof(rxp_t) = 400 bytes: ring 136, log 144, the rest 120
```

(The sizes are those of a 64-bit PC; on the SAMD21, `rxp_t` is 396 bytes.)

## On the bench

Wiring (Figure 1.2 of the book): a USB-to-serial adapter (3.3 V), its TX to D7 (RX of `Serial1`), GND to GND. Upload
`gateway/gateway.ino` (it needs the bench kit `AecBench` for the timer interrupt), open the Serial Monitor at
115200 baud, run `python3 pc/field.py <port>`. Type `busy 20`, `busy 2000`, then `stat` and `log`.

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Item | Value |
|---|---|
| RAM: `rxp_t` | 396 bytes: ring 136 (64 × 2 + 8), log 144 (16 × 8 + 16), packet 26, line 32, counters |
| Flash | `rxp.c` 1.6 KB, `rings.c` 0.6 KB (the project uses the log and `time_before`) |
| Stack | main loop: `rxp_poll` 208 bytes (the copy of the log for `log`) + `report` 168; interrupt: `rxp_isr_byte` 24 + `ev_put` 20 |

*Status: the host harness passes with the sanitizers; `rxp.c`, `rings.c` and the sketch compile with
`arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ (the sketch against a stub of the Arduino API; `io_xiao.cpp` needs the
Arduino SAMD core for a full build). Not yet run on a board.*
