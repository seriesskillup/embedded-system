# Chapter 11 project — the field statistics and the irrigation alarm (reference solution)

The reference solution of §12.8.2, on top of the node list and the console of Chapter 10, the timer service of
Chapter 9 and the packet front end of Chapter 8:

1. **The field** in a Fenwick tree of 64 bins (§11.2): each soil node counts once, in the bin of its latest value;
   every data packet moves it (two `fen_add`), then checks the driest 10 % against bin 20 and prints an `ALARM` line
   when the state changes. A forgotten or removed node leaves its bin.
2. **The driest reading of each minute** in a segment tree of 64 leaves used as a ring (§11.3): the packets lower the
   minute's lowest value; a timer of the heap (`T_MINUTE`) writes it into the next leaf once a minute.
3. **`stat`** (the console of Chapter 10) prints four lines, one per pass of the main loop: the median, the driest
   10 % and the alarm, the driest reading of the last hour, the packet counters.

No RTOS: one main loop and two interrupts. Build your own version first (Lab Manual, Chapter 11, "Project"), then compare.

| Folder / file | Context | What it is |
|---|---|---|
| `gateway/gateway.ino` | target (XIAO SAMD21) | the sketch, as in Chapter 10 |
| `gateway/src/gw.c`, `gw.h` | host and target | Chapter 10's gateway, with the field, the minute timer, the alarm and `stat` |
| `gateway/src/stats.*` | copies | from `examples/ch11_stats` |
| `gateway/src/bst.*`, `cmd_trie.c`, `bst_cfg.h` | copies | from `examples/ch10_trees` (the trie is unchanged: `stat` was already a word) |
| `gateway/src/heap.*` | copies | from `examples/ch09_heaps` |
| `gateway/src/frontend.*`, `io.h`, `hashcrc.*`, `crc16_table.c`, `io_xiao.cpp` | copies | as in Chapter 10 |
| `host/harness.c`, `io_fake.*` | host only | the tests of Chapter 10 and one per item of "What can go wrong" (§12.8.2) |
| `pc/field.py` | PC | plays the radio module and 16 soil nodes; `--silent n`, `--sorted`, `--dry` |
| `pc/make_cmd_trie.c` | PC | builds `cmd_trie.c` (as in Chapter 10) |

## Build and run the host harness

```sh
cd examples/ch11_stats/project_stats/host
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
    ../gateway/src/gw.c ../gateway/src/cmd_trie.c ../gateway/src/bst.c ../gateway/src/heap.c \
    ../gateway/src/stats.c ../gateway/src/frontend.c ../gateway/src/hashcrc.c ../gateway/src/crc16_table.c -o h && ./h
```

It prints:

```
field statistics harness: 761 of 761 checks passed
sizeof(gw_t) = 1864 bytes: front end 536, timers 292, tree 132, Fenwick 260, segment tree 256, the rest 388
```

Bench time is used: one minute = 1 000 ms. Tests 1–6 are those of Chapter 10 (with 20 timers instead of 19, and the
field counted in the silent-node and removal tests). The new ones:

7. **A value out of range:** 65 000 and 4 095 both go into bin 63; `stat` counts 16 nodes.
8. **The percentiles against a sort:** 200 rounds of 16 random values; the median (rank 8) and the driest 10 % (rank 2)
   equal a sort, and the alarm is on exactly when rank 2 is below bin 20.
9. **The alarm:** the field dries in 40 steps: one `ALARM` line; it is watered: one `ALARM over`; nothing else.
10. **The driest reading of the last hour:** 300 minutes of 4 random packets each; after every minute it equals the
    minimum of the last 60 minute lows, kept in the harness; `stat` prints it.

## On the bench

As in Chapter 10 (Figure 12.8). Run `python3 pc/field.py /dev/ttyUSB0 --dry`: after about a minute the board prints
`ALARM the driest 10 % are below bin 20 (raw 1280..1343)`. Type `stat` for the numbers.

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Item | Value |
|---|---|
| RAM: `gw_t` | 1 832 bytes: Chapter 10's 1 288, + Fenwick 260, bins 16, segment tree 256, the minute and the alarm 6, padding (the harness prints 1 864 on a 64-bit PC) |
| Flash: `gw.c` | 5.6 KB, + `stats.c` 0.3 KB |
| A packet's statistics | two `fen_add` (at most 7 steps each) and one `fen_find` (7 reads) |

*Status: the host harness passes with the sanitizers; `gw.c`, `stats.c` and the sketch compile with
`arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ (the sketch against a stub of the Arduino API; `io_xiao.cpp` needs the
Arduino SAMD core and was not compiled in this check). Not yet run on a board.*
