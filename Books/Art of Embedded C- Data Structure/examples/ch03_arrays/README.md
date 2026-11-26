# Chapter 3 — Arrays and Lookup Tables

| File | Context | What it shows |
|---|---|---|
| `arrays.h`, `arrays.c` | host-run, target | §3.2 in-place filter (write index); §3.3 prefix sums; §3.1.2 the lower bound (and a linear search to compare); §3.4 the NTC conversion; `u32_to_dec`, a number as text for the project |
| `ntc_table.c` | host-run, target | the 21-point NTC table (generated) |
| `gen_ntc_table.py` | PC | generates `ntc_table.c` from the R–T table of the NTC data sheet (`--step 10` for 11 points), `ntc_datasheet.c` (`--reference`), and `ntc_pow2_table.h` (`--pow2 6`, for Lab 3.3) |
| `ntc_float.c`, `ntc_float.h` | contrast only | the float Beta equation with `logf` (§3.4) |
| `ntc_datasheet.c`, `ntc_datasheet.h` | host reference | the R–T table of the data sheet in C, for the tests (generated) |
| `datasheet/` | reference | the NTC data sheet: links, `ntc_10k_3950_rt.csv` (the R–T table), the Beta equation compared |
| `main.c` | host-run | linear search against the lower bound (the primer of §3.1.2) |
| `contrast.h`, `contrast.c`, `test_contrast.c` | host-test | the weak versions of the Design choice boxes: erase-by-shift filter, naive range sum, off-by-one capacity check, `lo = mid` search (endless loop), divide-first interpolation; the test shows where each fails |
| `test_arrays.c` | host-test | every function against a reference; NTC table error against the data sheet |
| `lab/` | target (XIAO SAMD21) | the lab sketch: Labs 3.1–3.3 behind a menu, and the Your turn tasks (`lab/README.md`) |
| `project_thermo/` | host-test, target | the chapter project: the gateway's box thermometer (§4.9.3, `project_thermo/README.md`) |

## Build and run

```
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_arrays.c arrays.c ntc_table.c ntc_datasheet.c -o t -lm && ./t
gcc -std=c17 -Wall -Wextra -fsanitize=address,undefined test_contrast.c contrast.c arrays.c ntc_table.c ntc_datasheet.c -o tc -lm && ./tc
gcc -std=c17 -Wall -Wextra main.c arrays.c ntc_table.c -o demo && ./demo
arm-none-eabi-gcc -std=c17 -mcpu=cortex-m0plus -mthumb -Os -fstack-usage -c arrays.c
```

## Measured (GCC 13.2, `-Os`, Cortex-M0+ of the XIAO SAMD21)

| Item | Flash | Stack |
|---|---|---|
| `keep_in_range` | 40 B | 20 B |
| `prefix_build` | 30 B | 8 B |
| `u32_to_dec` | 98 B | 48 B |
| `linear_first_ge` | 40 B | 16 B |
| `lower_bound_u16` | 48 B | 20 B |
| `ntc_to_dC` + 84 B table | 112 B + 84 B | 32 B |

Whole-program comparison (newlib-nano, `--gc-sections`, compared with an empty program of 1 060 B):

| Program | Extra flash |
|---|---|
| one `snprintf("%lu")` | about 3.9 KB |
| NTC float formula with `logf` | about 4.9 KB |
| NTC table + interpolation | about 0.7 KB |

NTC table error against the data sheet (R–T table): worst 0.15 °C (host test output).
