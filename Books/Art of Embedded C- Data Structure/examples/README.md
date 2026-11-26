# Examples — *Art of Embedded C: Data Structures for Firmware*

The code of the book: one folder per chapter (`ch01_cost/` … `ch13_gateway/`), the problems (`problems/`), the bench kit (`libraries/AecBench`) and the tools (`tools/`). Each chapter folder has its own `README.md` with its build lines, what its tests print, and its measured sizes.

## This repository and the printed book

The repository keeps developing after the book is printed. Bugs are fixed, tests are added, and names are improved. So the code here may differ from a listing of the book in small ways. The table below lists every known difference. A row leaves the table when the code takes the name of the book, or when a new edition of the book takes the name of the code.

| Chapter | In the book (Rev-2) | In the repository now | Where |
|---|---|---|---|
| 1 | P1.04 "The call-stack budget from the call graph" | folder `P1.04_stack_budget` | `problems/ch01/` |
| 2 | `best_loads(watt, load_value, n, limit_w)` | parameter `value` | `ch02_bits/bits.c`, `bits.h` |
| 4 | `mail_t` member `pkt[MAIL_MAX]` | member `data` | `ch04_shared/shared.h`, `shared.c` |
| 7 | `pool_block` member `words[]` | member `data` | `ch07_lists/lists.h` (and the copies in `lab/src/`, `project_pool/`) |
| 7 | `chunk_t` member `payload[]` | member `data` | `ch07_lists/lists.h`, `lists.c` (and the copies) |
| 9 | comments "the last item fills the gap" | "fills the hole" | `ch09_heaps/heap.c` (and the copies in `lab/src/`, `ch13_gateway/`) |
| 13 | `rx.gap` (the mark after lost bytes) | `rx.hole`, `RX_HOLE` | `ch13_gateway/gateway/src/rx.c`, `rx.h` |

## Board setup

The tools of each level, the build lines, the bench kit and a first check are in the book, Appendix A, *Toolchain and Host Setup* (with §1.1.6). Pictures of the installation steps will be added here.
