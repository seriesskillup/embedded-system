# Chapter 2 project — the gateway's node bit sets (reference solution)

The reference solution of §4.9.2. The gateway keeps two sets of its 16 nodes, one word each (§2.2): the nodes it
**knows** (they joined or sent), and the nodes it **heard** this period. Every 5 minutes (5 s on the bench) it reports
the nodes heard and the nodes missing, `known & ~heard`, lowest first. Each node has a duplicate window of its last
64 sequence numbers, two words (§2.3): a repeat is dropped, a late packet is used, a number that leaves the window
without arriving is counted as lost, and a node that restarts its counter is detected. The 1 ms timer interrupt posts
event flags that the main loop takes all at once (§2.4). Until Chapter 8's node table, a node's number comes from its
ID: `(ID − BATCH) / 16`. No RTOS, no `malloc`.

| Folder / file | Context | What it is |
|---|---|---|
| `gateway/gateway.ino` | target (XIAO SAMD21) | the sketch: the 1 ms tick (TC3, the bench kit), `nodes_poll` in the main loop |
| `gateway/src/nodes.c`, `nodes.h` | host and target | the packets, the two sets, the windows, the event flags, the console |
| `gateway/src/bits.*` | copies | from `examples/ch02_bits` (`examples/tools/sync_lab_src.py`) |
| `gateway/src/bits_cfg.h` | both | the critical section on the target (PRIMASK); empty on the PC |
| `gateway/src/io.h`, `io_xiao.cpp` | port / target only | `millis()`, `Serial1`, `Serial`, the LED |
| `host/harness.c`, `io_fake.*` | host only | the tests: one per item of "What can go wrong" (§4.9.2) |
| `pc/field.py` | PC | plays the radio module and 16 nodes; `--repeat`, `--late`, `--loss`, `--restart`, `--silent` |

## Build and run the host harness

```sh
cd examples/ch02_bits/project_heard/host
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
    ../gateway/src/nodes.c ../gateway/src/bits.c -o h && ./h
```

It prints:

```
20 000 packets of 16 nodes: 18429 new, 1005 late, 965 repeats dropped, 582 lost + 24 holes = 606 never sent
node bit sets harness: 15 of 15 checks passed
sizeof(nodes_t) = 328 bytes: windows 192, the rest 136
```

(The sizes are those of a 64-bit PC; on the SAMD21, `nodes_t` is 320 bytes.)

## On the bench

Wiring (Figure 1.2 of the book): a USB-to-serial adapter (3.3 V), its TX to D7 (RX of `Serial1`), GND to GND. Upload
`gateway/gateway.ino` (it needs the bench kit `AecBench` for the 1 ms tick), open the Serial Monitor at 115200 baud,
run `python3 pc/field.py <port> --repeat 10 --late 5 --loss 3`. Watch the PERIOD lines; type `heard` and `stat`.
Stop the script with Ctrl+C: it prints what `stat` should show.

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Item | Value |
|---|---|
| RAM: `nodes_t` | 320 bytes: 16 windows of 12 bytes (192), two sets (8), packet 26, line 32, counters |
| Flash | `nodes.c` 1.4 KB, `bits.c` 0.8 KB |
| Stack | `nodes_poll` 240 bytes (the report line) + `put_members` 56; the tick interrupt 8 |

*Status: the host harness passes with the sanitizers; `nodes.c`, `bits.c` and the sketch compile with
`arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ (the sketch against a stub of the Arduino API; `io_xiao.cpp` needs the
Arduino SAMD core for a full build). Not yet run on a board.*
