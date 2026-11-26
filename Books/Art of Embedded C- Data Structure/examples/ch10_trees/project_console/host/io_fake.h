/* Chapter 10 project — the fake ports for the host harness: a clock you move, the front end's lines, two flash rows
 * in RAM, and a console whose USB buffer takes only fake_room bytes per pass. */
#ifndef IO_FAKE_H
#define IO_FAKE_H
#include "gw.h"
extern const io_t     io_fake;
extern const con_io_t con_fake;
extern uint32_t fake_ms;                       /* the clock */
extern size_t   fake_room;                     /* bytes the console takes per call of room() */
extern char     fake_out[65536];               /* everything the console wrote */
extern size_t   fake_out_n;
extern uint32_t fake_led_toggles;
void fake_reset(uint32_t start_ms);            /* clock, flash erased, console empty */
void fake_out_clear(void);
#endif
