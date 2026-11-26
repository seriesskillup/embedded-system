# Chapter 10 project — the gateway's node list and service console (reference solution)

The reference solution of §12.8.1, on top of the timer service of Chapter 9 and the packet front end of Chapter 8:

1. **The node list in ID order** in a search tree of 16 nodes (§10.2). A join adds the node; a forgotten or removed
   node leaves it. `list` reads it with `bst_next` (the next larger ID, one path down, no stack); `status` reports
   its height (the level walk of §10.3); every save rebuilds it balanced from the in-order walk.
2. **The console** on the USB port: the first word of a line goes to a trie in flash (§10.4), made on the PC by
   `pc/make_cmd_trie.c`; the command number picks a row of a table of handlers (no `switch`). Short forms work;
   ambiguous ones are refused with the matching commands.

No RTOS: one main loop and two interrupts. The console never blocks: a long answer is written one line per pass,
as much as the USB buffer takes. Build your own version first (Lab Manual, Chapter 10, "Project"), then compare.

| Folder / file | Context | What it is |
|---|---|---|
| `gateway/gateway.ino` | target (XIAO SAMD21) | the sketch: radio bytes and console characters to `gw.c`, then `gw_poll`, then `__WFI()` |
| `gateway/src/gw.c`, `gw.h` | host and target | the timers of Chapter 9, the node tree, the console and its nine commands |
| `gateway/src/cmd_trie.c` | host and target | the trie of the nine commands, 32 nodes, 128 bytes of flash (generated) |
| `gateway/src/bst_cfg.h` | both | sizes the tree pool of `bst.h` for 16 nodes |
| `gateway/src/bst.*` | copies | from `examples/ch10_trees` (`examples/tools/sync_lab_src.py`) |
| `gateway/src/heap.*` | copies | from `examples/ch09_heaps` |
| `gateway/src/frontend.*`, `io.h`, `hashcrc.*`, `crc16_table.c` | copies | the front end of Chapter 8 |
| `gateway/src/io_xiao.cpp` | target only | the ports: the front end's (as in Chapter 8) and the console's (USB, written only as far as it has room; the LED) |
| `host/harness.c`, `io_fake.*` | host only | the tests: one per item of "What can go wrong" (§12.8.1), and the commands |
| `pc/field.py` | PC | plays the radio module and 16 soil nodes; `--silent n`, `--sorted` |
| `pc/make_cmd_trie.c` | PC | builds `cmd_trie.c` |

## Build and run the host harness

```sh
cd examples/ch10_trees/project_console/host
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
    ../gateway/src/gw.c ../gateway/src/cmd_trie.c ../gateway/src/bst.c ../gateway/src/heap.c \
    ../gateway/src/frontend.c ../gateway/src/hashcrc.c ../gateway/src/crc16_table.c -o h && ./h
```

It prints:

```
node list and service console harness: 50 of 50 checks passed
sizeof(gw_t) = 1320 bytes: front end 536, timers 292, tree 132, the console and the rest 360
```

Bench time is used: one minute = 1 000 ms. The tests:

1. **A node goes silent:** 15 nodes send every 5 minutes, node 3 stops; after one hour it is forgotten exactly once:
   out of the hash table and the tree; the other 15 stay; 18 timers; 7 reports in 75 minutes.
2. **The counter wraps:** the clock starts at `0xFFFFF000`; the same test across the wrap; no timer is more than 1 ms late.
3. **A long `list` during a burst:** the USB buffer takes 16 bytes per pass; 16 packets arrive while the list is written;
   all 16 are counted, the list comes out complete and in ID order, the heartbeat stays on time, no line is dropped;
   `list a b` prints only the IDs from `a` to `b`.
4. **Short forms:** `li`, `lo`, `n`, `r`, `sa`, `stat`, `statu`, `time`, `timer` work; `l`, `s`, `st`, `t`, `ti` are
   refused with the matching commands; `saxyz` is refused; backspace works.
5. **The tree becomes a chain:** 16 joins in increasing ID order give height 16; `save` rebuilds it with height 5,
   and the save timer keeps it balanced.
6. **A node removed by hand:** `r 2f31a090` takes it out of the table, the tree and the heap at once; no `FORGET`
   comes later; when it joins again, it is back in the tree with a new check.

`python3 pc/field.py --check` checks the CRC of the script without a board. To rebuild the trie after a change of
the command list: `cd pc && gcc -std=c17 -Wall -I../gateway/src make_cmd_trie.c ../gateway/src/bst.c -o mk && ./mk > ../gateway/src/cmd_trie.c`.

## On the bench

1. Wiring (Figure 1.2 of the book): a USB-to-serial adapter (3.3 V): its TX to D7 (RX of `Serial1`), its RX to D6, GND to GND.
2. Upload `gateway/gateway.ino` (board: Seeeduino XIAO). Open the Serial Monitor at 115200 baud.
3. On the PC: `pip install pyserial`, then `python3 pc/field.py /dev/ttyUSB0` (Windows: `COM6`).
4. Type commands on the Serial Monitor: `li`, `status`, `timers`, `node 2f31a030`, `r 2f31a090`, `time 14:05`, `save` …
   Run the script with `--sorted`: `status` then reports a tree height of 16, and 5 after `save`.

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Item | Value |
|---|---|
| RAM: `gw_t` | 1 288 bytes: the front end of Chapter 8 528; timers 292 (heap 260, positions 32); node tree 132; line 64; output ring 128; log 60; the rest 84 (the harness prints 1 320 on a 64-bit PC) |
| Flash: `gw.c` | 4.5 KB, + the trie 128 bytes (`const`), + `bst.c` 1.1 KB |
| Stack: the deepest console command (`gw_console_char` → `exec_line` → `c_node`) | about 300 bytes (`gw_console_char` 144, `c_node` 128, plus the helpers) |

*Status: the host harness passes with the sanitizers; `gw.c`, `bst.c`, `heap.c`, `frontend.c` and the sketch compile with
`arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ (the sketch against a stub of the Arduino API; `io_xiao.cpp` needs the
Arduino SAMD core and was not compiled in this check). Not yet run on a board.*
