/* Chapter 2 project — the fake port for the host harness: a clock you move, a radio byte stream you fill,
 * console characters you type, the lines in one array, and the LED. */
#ifndef IO_FAKE_H
#define IO_FAKE_H
#include "nodes.h"
extern const io_t io_fake;
extern uint32_t fake_ms;
extern char     fake_out[1 << 20];
extern size_t   fake_out_n;
extern uint32_t fake_led_toggles;
void fake_reset(uint32_t start_ms);
void fake_radio(const uint8_t *b, size_t n);     /* bytes the radio module sends now */
void fake_type(const char *s);                   /* a console line (a newline is added) */
void fake_out_clear(void);
#endif
