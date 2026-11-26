# Chapter 2 — Bit Sets

| File / folder | Context | What it shows |
|---|---|---|
| `bits.h`, `bits.c` | host-test, target | §2.1.2 the lowest 1 bit, popcount (Kernighan, SWAR), the position of one bit (de Bruijn, as the M0+ has no CLZ); §2.2 a set in one word and its members, lowest first; §2.3 an array of words, ranges across words, the duplicate window of a node (64 numbers, 2 words); §2.4 event flags: post, take all, the lowest first; §2.5 every subset of `n` loads |
| `test_bits.c` | host-test | popcount on a million words; every range of 256 bits against one bit at a time; the window against a slow model on 300 random streams with losses, repeats, late packets and restarts |
| `contrast.h`, `contrast.c`, `test_contrast.c` | host-test | one bool per node, a filter that keeps only the last number, a list of the last 64 numbers, a flag cleared with a read-modify-write; prints the numbers of the design-choice tables |
| `lab/` | target | the four labs of the chapter (Lab Manual, Chapter 2) |
| `project_heard/` | host and target | the chapter project: the gateway's node bit sets (§4.9.2) |

The practice problems are in `../problems/ch02/`.

## Build and run

```
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_bits.c bits.c -o t && ./t
gcc -std=c17 -Wall -Wextra -fsanitize=address,undefined test_contrast.c contrast.c bits.c -o tc && ./tc
arm-none-eabi-gcc -std=c17 -mcpu=cortex-m0plus -mthumb -Os -fstack-usage -c bits.c
```

`./tc` prints the numbers of the book:

```
2.2 heard this period, 16 nodes: bool array 16 bytes, bitmask 4 bytes
2.3 103085 different packets (plus 5027 repeats): window accepts 103085; last-seq-only accepts 98068; list of 64 accepts 103085 with 6758792 compares (62.5 per packet)
2.3 RAM per node: window 12 bytes, last seq 4 bytes, list of 64 130 bytes
2.4 clear with a read-modify-write, timer interrupt in between: flags = 0x00 (want 0x01: the timer event)
2.4 take all at once: took 0x04, flags now 0x01: nothing lost
2.5 4 loads: 16 subsets
2.5 12 loads: 4096 subsets
2.5 20 loads: 1048576 subsets
```

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Function | Flash | Stack |
|---|---|---|
| `popcount_kern` / `popcount_swar` | 18 B / 54 B | 0 / 0 |
| `bit_index` (with its 32-byte table) | 20 B + 32 B | 0 |
| `set_to_list` | 34 B | 16 B |
| `bs_set_range` / `bs_clear_range` / `bs_count_range` (one `range_apply`, 98 B) | 10 B each | 8 B + 32 B |
| `seqwin_check` / `seqwin_holes` | 230 B / 34 B | 32 B / 16 B |
| `ev_take_all` / `ev_next` | 10 B / 32 B (on the board, with the PRIMASK section of `bits_cfg.h`: a few bytes more) | 0 / 8 B |
| `best_loads` | 92 B | 48 B |

RAM: a set of up to 32 nodes is 4 bytes; the window of one node is 12 bytes.
