/* Chapter 13 — the fake port of the whole gateway, for the integration harness. */
#ifndef IO_FAKE_H
#define IO_FAKE_H
#include "gw.h"
extern uint32_t fake_ms;                      /* the millisecond clock */
extern size_t   fake_room;                    /* what the USB buffer takes per pass */
extern char     fake_out[1u << 17];           /* the console, as the technician sees it */
extern char     fake_up[1u << 17];            /* the uplink: REC, ACK, NAK lines */
extern uint32_t fake_led_toggles;
extern uint16_t fake_moisture, fake_box_adc;
extern const io_t io_fake;
void fake_reset(uint32_t start_ms);
void fake_out_clear(void);
#endif
