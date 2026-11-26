# Chapter 8 project — the packet front end of the radio gateway (reference solution)

The front end sits between the receive path of Chapters 5 and 7 and the rest of the gateway. It receives binary packets on a UART,
checks their CRC, finds the handler of their type, finds the node by its 32-bit ID, drops repeats, and writes
one record line per new data packet: `REC <number> <seq> <mean> <min> <max> <tips>`. Nodes join with a `'J'`
packet and get a number from 0 to 15; the list of joined nodes is kept in flash, in two copies with a CRC.
Build your own version first (Lab Manual, Chapter 8, "Project: build the packet front end"), then compare.

| Folder / file | Context | What it is |
|---|---|---|
| `gateway/frontend.ino` | target (XIAO SAMD21) | the sketch: bytes from `Serial1` to `fe_feed`; `STAT?` on USB; forgets silent nodes once per minute |
| `gateway/src/frontend.c`, `frontend.h` | host and target | the logic: packet collector, CRC, type table, node table, repeats, the list in flash (A/B), counters |
| `gateway/src/io.h` | both | the port `io_t`: `now_ms`, `put_line`, `flash_read`, `flash_write` |
| `gateway/src/io_xiao.cpp` | target only | the adapter: `millis()`, `Serial`, and two flash rows written with the NVM controller of the SAMD21 |
| `gateway/src/hashcrc.*`, `crc16_table.c` | copies | from `examples/ch08_hash` (`examples/tools/sync_lab_src.py`) |
| `host/io_fake.c`, `io_fake.h` | host only | the adapter for the tests: a clock you move, lines in an array, two flash rows in RAM, and a power cut after any byte of a write |
| `host/harness.c` | host only | the tests: one per item of "What can go wrong" (§9.8.1), 2 000 leave/join cycles, and 10 000 mixed packets |
| `pc/send_packets.py` | PC | plays the radio module: 16 joins, then 10 000 data packets (1 % damaged, 5 % foreign, 3 % repeats) |

## Build and run the host harness

```sh
cd examples/ch08_hash/project_frontend/host
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src \
    harness.c io_fake.c ../gateway/src/frontend.c ../gateway/src/hashcrc.c ../gateway/src/crc16_table.c -o h && ./h
```

It prints `packet front end harness: 160 of 160 checks passed`.

## On the board

Open `gateway/frontend.ino`, upload to the XIAO SAMD21. Connect a USB-to-serial adapter (3.3 V): adapter TX → D7 (RX),
GND → GND. Open the Serial Monitor at 115 200 baud, then run `python3 pc/send_packets.py <port of the adapter>`
(needs `pip install pyserial`). Type `STAT?` and compare the counters with the numbers the script prints.
`python3 pc/send_packets.py --check` checks the CRC of the script without a board.

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Item | Value |
|---|---|
| RAM: `fe_t` (packet 26 B, node table 260 B, node records 192 B, counters 32 B, the rest) | 528 bytes (536 on a 64-bit PC: the port pointer has 8 bytes) |
| Flash of the logic: `frontend.c` | about 1.8 KB, + the type table 1 KB (`const`) |
| Stack: a data packet, `fe_feed` → `fe_packet` → `on_data` → `put_u32` | 16 + 16 + 80 + 48 = 160 bytes, plus `put_line` in the core |
| Stack: a join with a save, `fe_cfg_save` → `flash_write` | 288 bytes + the read-back buffer of the adapter (about 270 bytes) |

*Status: the host harness passes; the sketch compiles with `arm-none-eabi-gcc`/`g++` 13.2 against the Arduino SAMD core. Not yet run on a board.*
