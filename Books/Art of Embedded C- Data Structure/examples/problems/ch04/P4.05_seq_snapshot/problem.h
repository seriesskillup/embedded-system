/* P4.05 — A consistent copy with a sequence counter (§4.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* rd(): read one shared 32-bit word. The test may run the interrupt inside rd(), before the load, as a real
 * interrupt may come between any two instructions. Read every shared word with rd(), once per load you mean. */
uint32_t rd(const volatile uint32_t *p);
typedef struct { volatile uint32_t gen; volatile uint32_t seq, moisture, battery_mv; } snap_t;
typedef struct { uint32_t seq, moisture, battery_mv; } reading_t;
uint32_t snap_read(const snap_t *r, reading_t *out);

#endif
