/* Chapter 12 project — the fake port for the host harness: a millisecond clock you move, console lines you type,
 * the output lines in one array. */
#ifndef IO_FAKE_H
#define IO_FAKE_H
#include <stddef.h>
#include "mesh.h"
extern const io_t io_fake;
extern uint32_t   fake_ms;
extern char       fake_out[1 << 18];
void fake_reset(uint32_t start_ms);
void fake_type(const char *s);                  /* a console line (a newline is added) */
void fake_run(meshgw_t *g, uint32_t ms);        /* time goes on 1 ms per step; the main loop polls */
void fake_out_clear(void);
#endif
