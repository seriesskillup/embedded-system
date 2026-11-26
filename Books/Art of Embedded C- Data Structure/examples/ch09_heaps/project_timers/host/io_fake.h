/* Chapter 9 project — the fake port for the host harness: a clock you move, the gateway's lines, two flash rows in
 * RAM, and the LED. */
#ifndef IO_FAKE_H
#define IO_FAKE_H
#include "gw.h"
extern const io_t io_fake;
extern uint32_t fake_ms;                       /* the clock */
extern char     fake_out[65536];               /* every line the gateway wrote, REC lines left out */
extern size_t   fake_out_n;
extern uint32_t fake_led_toggles;
void fake_reset(uint32_t start_ms);            /* clock, flash erased, output empty */
void fake_out_clear(void);
void fake_led(bool on);
#endif
