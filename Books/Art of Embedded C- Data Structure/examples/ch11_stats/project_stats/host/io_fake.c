/* Chapter 11 project — the fake ports (see io_fake.h). */
#include <string.h>
#include "io_fake.h"

uint32_t fake_ms;
size_t   fake_room = 64;
char     fake_out[65536];
size_t   fake_out_n;
uint32_t fake_led_toggles;
static uint8_t flash[2][CFG_ROW];
static bool led;

static uint32_t f_now(void) { return fake_ms; }
static void     f_put(const char *s) { (void)s; }                 /* the front end's REC / ACK lines: not checked here */
static void     f_read(uint8_t copy, uint8_t *buf) { memcpy(buf, flash[copy], CFG_ROW); }
static bool     f_write(uint8_t copy, const uint8_t *buf) { memcpy(flash[copy], buf, CFG_ROW); return true; }
const io_t io_fake = { f_now, f_put, f_read, f_write, NULL };     /* gw_init sets the hook */

static size_t c_room(void) { return fake_room; }
static void   c_write(const char *s, size_t n) { if (fake_out_n + n < sizeof fake_out) { memcpy(fake_out + fake_out_n, s, n); fake_out_n += n; fake_out[fake_out_n] = '\0'; } }
static void   c_led(bool on) { if (on != led) fake_led_toggles++; led = on; }
const con_io_t con_fake = { c_room, c_write, c_led };

void fake_out_clear(void) { fake_out_n = 0; fake_out[0] = '\0'; }
void fake_reset(uint32_t start_ms)
{
    fake_ms = start_ms; fake_room = 64; fake_led_toggles = 0; led = false;
    memset(flash, 0xFF, sizeof flash);
    fake_out_clear();
}
