/* Chapter 8 project — the fake port for the host harness: a clock you move, the lines in an array,
 * two flash rows in RAM, and a power cut that can stop a flash write after any number of bytes. */
#ifndef IO_FAKE_H
#define IO_FAKE_H
#include "io.h"
extern const io_t io_fake;
extern uint32_t fake_ms;                       /* the clock */
extern char     fake_lines[64][160];            /* the last 64 lines */
extern int      fake_nlines;                   /* lines written since fake_reset() */
extern uint8_t  fake_flash[2][CFG_ROW];        /* copy A and copy B */
extern int      fake_cut_after;                /* -1: no power cut; k: the next write stops after k bytes */
extern int      fake_writes;
void fake_reset(void);                         /* clock 0, no lines, both rows erased (0xFF) */
const char *fake_last(void);
#endif
