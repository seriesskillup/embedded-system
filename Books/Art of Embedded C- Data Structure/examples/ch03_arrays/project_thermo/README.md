# Chapter 3 project: the gateway's box thermometer with interval statistics (reference solution)

The gateway keeps its battery and electronics in a box on a pole in the field; this project measures the temperature of that box (§4.9.3). An NTC thermistor is read once per second (once per minute in the field), converted with the lookup table of §3.4, and kept for the last hour; any average of the last hour is one subtraction of prefix sums (§3.3). Build your own version first (Lab Manual of Chapter 3, "Project: build the box thermometer"). Then compare with this one.

| File | Kind | What it is |
|---|---|---|
| `thermo/src/history.c`, `history.h` | host-test and target | the last hour: a ring of 3 600 samples and a ring of 3 601 running totals; any range sum is one subtraction; the minimum and maximum in one scan of one or two pieces of the ring |
| `thermo/src/stats.c`, `stats.h` | host-test and target | average (one subtraction), minimum and maximum (one scan) of the newest `n` samples |
| `thermo/src/report.c`, `report.h` | host-test and target | the report text without `snprintf`: a bounded text buffer, `dC_to_text()` (text in C: Chapter 10, §10.1.3) |
| `thermo/src/arrays.c`, `arrays.h`, `ntc_table.c` | copies | the chapter's code: `u32_to_dec`, `ntc_to_dC` and the 21-point table |
| `thermo/thermo.ino` | target (Arduino, XIAO SAMD21) | once per second: read A0 16 times, convert, store; button D1: print the report |
| `test_thermo.c` | host-test | history and stats against a slow reference (constant, ramp, random, totals across the 2³² wrap, negative values); the first hour; table limits; `dC_to_text` for every `int16_t` |
| `sim.c` | host | two simulated hours through the whole chain (ADC values from the NTC data sheet → table → history → report), no board |

## Host tests

```sh
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -Ithermo/src \
    test_thermo.c thermo/src/history.c thermo/src/stats.c thermo/src/report.c \
    thermo/src/arrays.c thermo/src/ntc_table.c -o t && ./t
```

## Without the board

```sh
gcc -std=c17 -Wall -Ithermo/src -I.. sim.c thermo/src/history.c thermo/src/stats.c \
    thermo/src/report.c thermo/src/arrays.c thermo/src/ntc_table.c ../ntc_datasheet.c -lm -o sim && ./sim
```

It prints three reports: after 10 minutes, during the hand on the sensor at 1:31, and after 2 hours.

## On the XIAO SAMD21

1. Wire the divider and the button as in Figure 4.8: 3.3 V – NTC – A0 – 10 kΩ – GND; a button from D1 to GND.
2. Open `thermo/thermo.ino` in the Arduino IDE (board: Seeeduino XIAO). The files in `thermo/src/` are compiled with it.
3. Open the Serial Monitor at 115200 baud, wait a minute, and press the button. Hold the sensor in your hand for a minute and press it again.
4. Optional: a logic analyzer on D9 (the work of each second) and D10 (the report computation).

Size on the Cortex-M0+ (`arm-none-eabi-gcc` 13.2, `-Os`): `history.c` 464 bytes, `stats.c` 92 bytes,
`report.c` 763 bytes, `arrays.c` 368 bytes, table 84 bytes: about 1.8 KB of flash for the project's own C code.
RAM: 21 624 bytes for `history_t` (7 200 for the samples, 14 404 for the totals, 20 for the rest).

*Status: host tests pass; compiled for the SAMD21 against the Arduino SAMD core 1.8.9 (in the Rev-0 repository). Not yet run on a board.*
