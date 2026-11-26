# The NTC thermistor of Chapter 3 — data sheet

**Part:** 10 kΩ NTC thermistor, B = 3950 K, epoxy bead with leads
(for example Adafruit product 372, "10K Precision Epoxy Thermistor - 3950 NTC").

| Link | What it is |
|---|---|
| https://www.adafruit.com/product/372 | product page: R25 = 10 kΩ ±1 %, B25/50 = 3950 K ±1 %, −55 to 125 °C |
| https://cdn-shop.adafruit.com/datasheets/103_3950_lookuptable.pdf | resistance–temperature (R–T) table of the part |

The PDF is not copied into this repository (no licence for redistribution is given). Download it from the link.
`ntc_10k_3950_rt.csv` holds its R–T table from −25 to 85 °C (one row per °C), typed from the PDF.
`gen_ntc_table.py` reads this file: the tables of the chapter and the reference of the host tests come from it.

## The numbers used in the book

- `R25` = 10 kΩ at `T0` = 25 °C = 298.15 K (the resistance at 25 °C)
- `B25/50` = 3950 K (the B constant, measured between 25 °C and 50 °C)
- The Beta equation built from these two numbers: `R = R25 × e^(B × (1/T − 1/T0))`, with `T` in kelvin.
  Only the float contrast `ntc_float.c` uses it.
- Between two rows of the R–T table, the temperature is read linearly in `ln(R)`.

## Selected points of the R–T table, and the Beta equation

| T (°C) | R from the R–T table (kΩ) | R from the Beta equation (kΩ) | Beta equation, read as a temperature (°C) |
|---:|---:|---:|---:|
| −20 | 87.43 | 105.39 | −16.9 |
| −10 | 51.82 | 58.25 | −7.9 |
| 0 | 31.77 | 33.62 | 1.1 |
| 10 | 19.68 | 20.18 | 10.5 |
| 20 | 12.47 | 12.54 | 20.1 |
| 25 | 10.00 | 10.00 | 25.0 |
| 30 | 8.064 | 8.037 | 29.9 |
| 40 | 5.327 | 5.301 | 39.9 |
| 50 | 3.592 | 3.588 | 50.0 |
| 60 | 2.472 | 2.486 | 60.2 |
| 70 | 1.735 | 1.760 | 70.4 |
| 80 | 1.243 | 1.270 | 80.7 |

The Beta equation is exact at 25 °C and 50 °C (where B is measured) and within about 0.5 °C from 10 to 70 °C.
Far from that range it drifts: about 1 °C at 0 °C and 3 °C at −20 °C. That is why the book builds its tables
from the R–T table itself.
