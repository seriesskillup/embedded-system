# Chapter 13 — The Gateway, Put Together

The joined field gateway: one firmware for the XIAO SAMD21 from the projects of Chapters 2 to 12, its integration
harness on the PC, and the field script for the bench.

| Folder / file | Context | What it is |
|---|---|---|
| `gateway/gateway.ino` | target (XIAO SAMD21) | the sketch: the SysTick hook and the radio interrupt (the bench kit's timer, 87 us), the console, `gw_poll` |
| `gateway/src/gw.c`, `gw.h` | host and target | the gateway: the parts joined, the 17-word console, the timers, the hooks |
| `gateway/src/rx.c`, `rx.h` | host and target | the receive path: the interrupt's ring with marks (Ch 5), packets into the pool and the queue (Ch 7), the event log |
| `gateway/src/frontend.*` | host and target | Chapter 8's front end, with Chapter 2's window per node and the `'N'` packet (Ch 12) |
| `gateway/src/cfg.*`, `mesh.*`, `history.*` | host and target | Chapters 6, 12 and 3's project parts, with a command function each (`history_cfg.h`: 60 samples) |
| `gateway/src/cmd_trie.c` | host and target | the trie of the 17 words, made by `pc/make_cmd_trie.c` |
| `gateway/src/bits.*`, `arrays.*`, `ntc_table.c`, `shared.*`, `shared_cfg.h`, `rings.*`, `stacks.*`, `lists.*`, `hashcrc.*`, `crc16_table.c`, `heap.*`, `bst.*`, `stats.*`, `graphs.*` | copies | the libraries of Chapters 2 to 12 (`examples/tools/sync_lab_src.py`) |
| `gateway/src/bits_cfg.h`, `rings_cfg.h`, `lists_cfg.h`, `bst_cfg.h` | host and target | the libraries' configuration: one critical section (Chapter 4's), the pool, the trie pool |
| `gateway/src/io.h`, `io_xiao.cpp` | port / target only | the port of the whole gateway, and its XIAO version (flash rows, A0, A1, stack painting, USB) |
| `host/harness.c`, `io_fake.*` | host only | the integration harness: the joints of Table 13.11 |
| `host/irq_model.*` | copies | Chapter 4's model of PRIMASK and the interrupt, for the critical sections on the PC |
| `pc/field.py` | PC | plays the radio module, 16 nodes and their mesh reports (needs pyserial); `--cut`, `--silent`, `--dry` |
| `pc/make_cmd_trie.c` | PC | builds `cmd_trie.c` from the 17 words |

The practice problems are in `../problems/ch13/`.

## Build and run the integration harness

```sh
cd examples/ch13_gateway/host
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src -I. harness.c io_fake.c \
    irq_model.c ../gateway/src/[a-z]*.c -o h && ./h
```

It prints:

```
gateway integration harness: 38 of 38 checks passed
sizeof(gw_t) = 5440 bytes on this PC: rx 728, front end 744, timers 292, tree 132, field 516, mesh 520, settings 656, box 372, console 1024
```

## On the bench

Figure 13.5 of the book: `pc/field.py` on a USB-to-serial adapter into D7, the Serial Monitor on USB, a
potentiometer on A0, the NTC divider on A1. Upload `gateway/gateway.ino`, then run `python3 pc/field.py <port>`.

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Item | Value |
|---|---|
| RAM: `gw_t` | 5 240 bytes: output ring 1 024, front end 736, settings 652, receive path 644, mesh 512, box 372, timers 292, field 260, driest hour 256, node list 132, the rest 360 |
| Flash: the gateway's own code and tables | about 23.5 KB (after the linker's garbage collection), the Arduino core not included |
| Stack | about 950 bytes at the deepest (`gw_poll` 176, `mesh_gw_rebuild` 560, `mesh_mst` 184), about 1.1 KB with an interrupt |

*Status: the integration harness passes with the sanitizers; every file and the sketch compile with
`arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ (the sketch against a stub of the Arduino API). Not yet run on a board.*
