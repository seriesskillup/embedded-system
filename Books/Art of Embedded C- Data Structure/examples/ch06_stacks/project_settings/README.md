# Chapter 6 project — the gateway's settings console and its dry-spell watch (reference solution)

The reference solution of §7.8.2. The gateway's settings live in a tree in flash (`radio`, `report`, `alarm`,
`node`, with their values in RAM); `show` prints every setting with its full path, walking the tree with an
explicit stack of 8 entries (§6.4). `set <path> <value>` checks the path and the range, and pushes the old value
onto an undo stack of 8 entries that forgets its oldest entry when full (§6.2); `undo` pops it. Once a minute the
gateway reads its own reference soil sensor (A0), and a monotonic stack of the readings that still wait for a
wetter one reports every dry spell when it ends (§6.3): one `SPELL` line per reading, for the longest spell it
ends, if it lasted at least `alarm.spell` minutes. `stat` shows the deepest stack seen, by stack painting.
No RTOS, no `malloc`.

| Folder / file | Context | What it is |
|---|---|---|
| `gateway/gateway.ino` | target (XIAO SAMD21) | the sketch: paint the stack, `cfg_poll` in the main loop |
| `gateway/src/cfg.c`, `cfg.h` | host and target | the settings tree, set and undo, the dry-spell watch, the console |
| `gateway/src/stacks.*` | copies | from `examples/ch06_stacks` (`examples/tools/sync_lab_src.py`) |
| `gateway/src/io.h`, `io_xiao.cpp` | port / target only | `millis()`, `Serial` (USB), the LED, `analogRead(A0)`, stack painting |
| `host/harness.c`, `io_fake.*` | host only | the tests: one per item of "What can go wrong" (§7.8.2) |

## Build and run the host harness

```sh
cd examples/ch06_stacks/project_settings/host
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
    ../gateway/src/cfg.c ../gateway/src/stacks.c -o h && ./h
```

It prints:

```
20 000 noisy readings: 1620 spells of 6 minutes or more, at most 22 readings open at once
settings console harness: 13 of 13 checks passed
sizeof(cfg_t) = 656 bytes: open readings 512, undo 44, the rest 100
```

(The sizes are those of a 64-bit PC; on the SAMD21, `cfg_t` is 652 bytes.)

## On the bench

Wiring (Figure 1.2 of the book): a 10 kΩ potentiometer between 3V3 and GND, its wiper on A0. Upload `gateway/gateway.ino`,
open the Serial Monitor at 115200 baud. Type `show`, `set alarm.spell 5`, `undo`. Turn the potentiometer down
a little every few seconds for half a minute, then up: a `SPELL` line reports the dry spell. Type `spell` and `stat`.

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Item | Value |
|---|---|
| RAM: `cfg_t` | 652 bytes: open readings 512 (64 × 8), undo 44, settings 12, line 40, the rest |
| Flash | `cfg.c` 2.4 KB (with the tree and the limits), `stacks.c` 0.5 KB |
| Stack | the deepest path: `cfg_poll` 184 → `menu_walk` 64 → `show_one` 80, about 330 bytes plus the core's `Serial` calls |

*Status: the host harness passes with the sanitizers; `cfg.c`, `stacks.c` and the sketch compile with
`arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ (the sketch against a stub of the Arduino API; `io_xiao.cpp`
needs the Arduino SAMD core for a full build). Not yet run on a board.*
