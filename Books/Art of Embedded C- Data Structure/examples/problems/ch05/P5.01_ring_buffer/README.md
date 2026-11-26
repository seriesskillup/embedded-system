# P5.01 (M) — A byte ring buffer for a UART

Chapter 5, §5.2. Level: **Medium**.

**The situation.** The receive interrupt of the gateway puts the bytes of the radio module into a ring buffer; the main loop takes them out (§5.2).

**Your task.** Complete `rb_put`, `rb_get` and `rb_count` for a ring buffer of `RB_N = 16` bytes with free-running counters. `rb_put` returns false when the buffer is full; `rb_get` returns false when it is empty.

**Example.** After 16 puts, the 17th put fails; after one get, one put works again. The counters may pass `0xFFFFFFFF`.

**Hint.** Slot = counter `& (RB_N − 1)`; fill level = `wr − rd` (§5.1.2, §5.2). Never reset the counters.

```c
#define RB_N 16u
typedef struct { uint8_t buf[RB_N]; uint32_t wr, rd; } rb_t;
bool rb_put(rb_t *r, uint8_t b);
bool rb_get(rb_t *r, uint8_t *b);
uint32_t rb_count(const rb_t *r);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P5.01_ring_buffer.c`. Try the problem first.
