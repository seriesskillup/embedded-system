# Chapter 9 project — the gateway's timer service

The reference solution of §9.8.2: on top of the packet front end of Chapter 8, one heap of timers with a position table
(§9.2, §9.3) keeps the silence check of every soil node, the save of the node list, the report and the heartbeat.

| Folder / file | What it is | Context |
|---|---|---|
| `gateway/gateway.ino` | the sketch: the main loop, the tiny command `r <id>` | target |
| `gateway/src/gw.c`, `gw.h` | the timer service: the jobs of Table 9.1, `gw_poll`, `gw_remove` | host-test and target |
| `gateway/src/heap.c`, `heap.h` | a copy of `../heap.*` | host-test and target |
| `gateway/src/frontend.*`, `hashcrc.*`, `crc16_table.c`, `io.h` | the front end of Chapter 8 (copies) | host-test and target |
| `gateway/src/io_xiao.cpp` | the port on the XIAO: the clock, the lines on USB, the flash rows, the LED | target only |
| `host/harness.c`, `io_fake.*` | the failure modes of §9.8.2 on the PC | host-test |
| `pc/field.py` | plays the radio module and 16 soil nodes (needs pyserial) | PC |

## Build and run

```sh
cd examples/ch09_heaps/project_timers/host
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
    ../gateway/src/gw.c ../gateway/src/heap.c ../gateway/src/frontend.c ../gateway/src/hashcrc.c \
    ../gateway/src/crc16_table.c -o h && ./h
```

It prints:

```
timer service harness: 25 of 25 checks passed
sizeof(gw_t) = 896 bytes: front end 536, timers 292 (heap 260, positions 32)
```

On the board: the bench of Figure 1.2 of the book (`python3 pc/field.py <port>`, `--silent 3` to stop a node), the Serial
Monitor at 115200 baud; type `r 2F31A090` + Enter to remove a node.

*Status: the host harness passes; the C files and the sketch compile with `arm-none-eabi-gcc`/`g++` 13.2 against a
stub of the Arduino API (`io_xiao.cpp` needs the SAMD21 headers of the core and is not compiled in this check).
Not yet run on a board.*
