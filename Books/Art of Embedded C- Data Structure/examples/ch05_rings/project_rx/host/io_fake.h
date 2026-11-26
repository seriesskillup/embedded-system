/* Chapter 5 project — the fake port for the host harness: a microsecond clock you move, a radio byte stream
 * that a fake interrupt delivers one byte per 87 us, console characters you type, the lines in one array, the LED. */
#ifndef IO_FAKE_H
#define IO_FAKE_H
#include <stddef.h>
#include "rxp.h"
extern const io_t io_fake;
extern rxp_t     *fake_g;                        /* the gateway the fake interrupt feeds */
extern uint64_t   fake_us;
extern char       fake_out[1 << 21];
extern size_t     fake_out_n;
extern uint32_t   fake_led_toggles;
void fake_reset(uint64_t start_us, rxp_t *g);
void fake_radio(const uint8_t *b, size_t n);     /* bytes the radio module sends, from now on, one per 87 us */
void fake_pause(uint32_t us);                    /* the radio module is silent this long before its next byte */
int  fake_radio_idle(void);                      /* every queued byte has been delivered */
void fake_type(const char *s);                   /* a console line (a newline is added) */
void fake_run(uint32_t us);                      /* time goes on: the interrupt delivers bytes; the main loop polls */
void fake_out_clear(void);
#endif
