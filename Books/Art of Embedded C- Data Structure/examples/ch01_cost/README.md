# Chapter 1 — The Memory Cost Model

| File / folder | Context | What it shows |
|---|---|---|
| `costs.h`, `costs.c` | host-test, target | §1.2 a linear search and the lower bound, with their comparisons; §1.3 a bump arena and a pool of 64 blocks of 32 bytes (a free list in an array); §1.4 the node record in two field orders, pinned with `_Static_assert`; §1.5 the calibration table of Chapter 3 as a `const` table in flash |
| `test_costs.c` | host-test | the searches against a scan, the arena, the pool against a model over 100 000 random gets and puts, the heap kept whole |
| `contrast.h`, `contrast.c`, `test_contrast.c` | host-test | a first-fit heap of 2 048 bytes (a small `malloc`), the packed record, the table in RAM; prints the numbers of the design-choice tables |
| `lab/` | target | the three labs of the chapter (Lab Manual, Chapter 1) |

The practice problems are in `../problems/ch01/`. Chapter 1 has no chapter project.

## Build and run

```
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_costs.c costs.c contrast.c -o t && ./t
gcc -std=c17 -Wall -Wextra test_contrast.c costs.c contrast.c -o tc && ./tc
arm-none-eabi-gcc -std=c17 -mcpu=cortex-m0plus -mthumb -Os -ffunction-sections -fdata-sections -fstack-usage -c costs.c contrast.c
arm-none-eabi-objdump -h costs.o contrast.o
```

`./tc` prints the numbers of the book:

```
1.2 n =   16: linear average 8.5, worst 16 (absent 16); binary worst 5
1.2 n =  256: linear average 128.5, worst 256 (absent 256); binary worst 9
1.2 n = 4096: linear average 2048.5, worst 4096 (absent 4096); binary worst 13
1.3 first-fit heap, 2 048 B: 954 of 50493 allocations failed, 946 of them with enough free bytes in pieces; the largest free block fell to 8 B; the worst search walked 91 blocks
1.3 pool of 64 x 32 B: 1402 of 50711 gets failed, 1402 of them with all 64 blocks in use
1.4 node record: mixed order 20 B, sorted by size 12 B, packed 12 B; 16 nodes: 320 B, 192 B, 192 B
```

`objdump -h` shows the table in two places: `.rodata.ntc_adc_flash` (42 bytes, flash only) and `.data.ntc_adc_ram`
(42 bytes of RAM, with its initial values in flash).

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Function | Flash | Stack |
|---|---|---|
| `lin_find` / `lower_bound32` (with the counters) | 30 B / 40 B | 12 B / 16 B |
| `arena_alloc` | 36 B | 8 B |
| `pool_get` / `pool_put` / `pool_init` | 64 B / 40 B / 48 B | 8 B / 8 B / 0 |
| `ff_alloc` / `ff_free` (contrast) | 116 B / 92 B | 24 B / 24 B |
| reading `id`: sorted / packed | 1 instruction / 10 instructions | 0 |
