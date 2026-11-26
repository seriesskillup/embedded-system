# Chapter 7 project — the gateway's packet pool and receive queue (reference solution)

The reference solution of §7.8.3: the second half of the gateway's receive path. Bytes from the radio module become
one packet (length byte, a pause of 3 ms = a new packet); the packet takes a block of a pool of 8 blocks (§7.4) and
joins the tail of the receive queue, an intrusive FIFO list (§7.3). The main loop takes one packet per pass, writes it
to USB as `PKT <len> <hex>`, and frees its block. The timers (the heartbeat, the report, and the technician's
`hold <ms>`) live in one intrusive list sorted by deadline (§7.2, §7.3). No RTOS, no `malloc`.

| Folder / file | Context | What it is |
|---|---|---|
| `gateway/gateway.ino` | target (XIAO SAMD21) | the sketch: `rxq_poll` in the main loop |
| `gateway/src/rxq.c`, `rxq.h` | host and target | the assembler, the pool and the queue, the consumer, the timers, the console |
| `gateway/src/lists.*` | copies | from `examples/ch07_lists` (`examples/tools/sync_lab_src.py`) |
| `gateway/src/lists_cfg.h` | both | sizes the pool: 8 blocks of 32 bytes on the M0+ (40 on a 64-bit PC, where the link is 8 bytes) |
| `gateway/src/io.h`, `io_xiao.cpp` | port / target only | `millis()`, `Serial1`, `Serial`, the LED |
| `host/harness.c`, `io_fake.*` | host only | the tests: one per item of "What can go wrong" (§7.8.3) |
| `pc/field.py` | PC | plays the radio module and 16 soil nodes (needs pyserial) |

## Build and run the host harness

```sh
cd examples/ch07_lists/project_pool/host
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
    ../gateway/src/rxq.c ../gateway/src/lists.c -o h && ./h
```

It prints:

```
20 000 packets: 19557 forwarded, 443 dropped with the pool empty, queue max 8
packet pool and receive queue harness: 22 of 22 checks passed
sizeof(rxq_t) = 536 bytes: pool 344, timers 48, the rest 144; one block 40
```

(The sizes are those of a 64-bit PC; on the SAMD21, `rxq_t` is 424 bytes, the pool 272, one block 32.)

## On the bench

Wiring (Figure 1.2 of the book): a USB-to-serial adapter (3.3 V), its TX to D7 (RX of `Serial1`), GND to GND. Upload
`gateway/gateway.ino`, open the Serial Monitor at 115200 baud, run `python3 pc/field.py <port>`. Type `hold 3000`:
the PKT lines stop for 3 s, then the waiting packets come out in order; `stat` shows the low-water mark and the drops.

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Item | Value |
|---|---|
| RAM: `rxq_t` | 424 bytes: pool 272 (8 × 32 + flags + counters), timers 3 × 12 + head, queue 12, packet 26, line 32, the rest |
| Flash | `rxq.c` 1.4 KB, `lists.c` 0.6 KB |
| Stack | the deepest: `report` 216 bytes (its line buffer), from `rxq_poll` 128 |

*Status: the host harness passes with the sanitizers; `rxq.c`, `lists.c` and the sketch compile with
`arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ (the sketch against a stub of the Arduino API; `io_xiao.cpp` needs the
Arduino SAMD core and was not compiled in this check). Not yet run on a board.*
