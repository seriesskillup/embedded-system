# The bench check

`ch00_bench_check.ino` checks that the board, the Arduino IDE, the board package and the bench kit `AecBench` work
together (Lab Manual, Setting Up the Bench). It prints the overhead of a measurement and a few first costs on the Cortex-M0+:
an addition, a division (a library call), a shift, a sum of 64 table entries from flash and from RAM. D9 (probe A)
pulses during every measured section; D10 (probe B) gives a 1 ms pulse every 10 ms for checking a logic analyzer.

Board: **Seeeduino XIAO** (the XIAO SAMD21). Serial Monitor: 115200 baud. The last line must say `bench check: OK`.
