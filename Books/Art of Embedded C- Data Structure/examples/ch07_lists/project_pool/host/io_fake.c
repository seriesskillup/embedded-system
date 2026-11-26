/* Chapter 7 project — the fake port (see io_fake.h). */
#include <string.h>
#include "io_fake.h"

uint32_t fake_ms;
char     fake_out[1 << 20];
size_t   fake_out_n;
uint32_t fake_led_toggles;
static uint8_t radio[1 << 16]; static size_t r_head, r_tail;
static char con[256]; static size_t c_head, c_tail;
static bool led;

static uint32_t f_now(void) { return fake_ms; }
static int f_radio(void) { return r_head == r_tail ? -1 : radio[r_tail++ & 0xFFFFu]; }
static int f_con(void) { return c_head == c_tail ? -1 : con[c_tail++ & 0xFFu]; }
static void f_put(const char *s)
{
    size_t n = strlen(s);
    if (fake_out_n + n + 2u < sizeof fake_out) { memcpy(fake_out + fake_out_n, s, n); fake_out_n += n; fake_out[fake_out_n++] = '\n'; fake_out[fake_out_n] = '\0'; }
}
static void f_led(bool on) { if (on != led) fake_led_toggles++; led = on; }
const io_t io_fake = { f_now, f_radio, f_con, f_put, f_led };

void fake_radio(const uint8_t *b, size_t n) { for (size_t i = 0; i < n; i++) radio[r_head++ & 0xFFFFu] = b[i]; }
void fake_type(const char *s) { while (*s) con[c_head++ & 0xFFu] = *s++; con[c_head++ & 0xFFu] = '\n'; }
void fake_out_clear(void) { fake_out_n = 0; fake_out[0] = '\0'; }
void fake_reset(uint32_t start_ms) { fake_ms = start_ms; r_head = r_tail = c_head = c_tail = 0; led = false; fake_led_toggles = 0; fake_out_clear(); }
