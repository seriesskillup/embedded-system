# P5.07 (M) — Three buffers for a slow consumer

Chapter 5, §5.5. Level: **Medium**.

**The situation.** The gateway sometimes sends a whole block of the fast radio link (§5.5) on over USB, and the USB host now and then takes longer than one half period. With two halves, the DMA then writes into the half the CPU still uses. Three buffers give the CPU up to two block periods for one block, as long as the average stays below one.

**Your task.** Complete the ring of three buffers: the DMA fills buffer 0, 1, 2, 0, …; `tb_dma_done(t, i)` is called from the DMA interrupt when buffer `i` is full and the DMA starts on `(i + 1) % 3`. Count an **overrun** in `t->overruns` when the DMA starts on a buffer that the main loop has not released. `tb_take` returns the oldest full buffer that is not taken yet (in the order 0, 1, 2, 0, …), or false; `tb_release` frees it. Keep the flags in one byte, like `ready_mask` of §5.5.

**Example.** DMA done 0, done 1 (the CPU took nothing yet: buffer 2 is free, no overrun), take → 0, done 2 → the DMA starts on 0, still taken: one overrun.

**Hint.** one bit per buffer: set when it is full, cleared on release. The overrun test in the interrupt looks at the bit of the buffer the DMA starts on, `(i + 1) % 3`, not at buffer `i` (§5.5).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P5.07_triple_buffer.c`. Try the problem first.
