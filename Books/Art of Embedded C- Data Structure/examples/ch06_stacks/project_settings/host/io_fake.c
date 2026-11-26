/* Chapter 6 project — the fake port (see io_fake.h). */
#include <string.h>
#include "io_fake.h"

uint32_t fake_ms;
uint16_t fake_moisture;
char     fake_out[1 << 20];
size_t   fake_out_n;
uint32_t fake_led_toggles;
static char con[1024]; static size_t c_head, c_tail;
static bool led;

static uint32_t f_now(void) { return fake_ms; }
static int f_con(void) { return c_head == c_tail ? -1 : con[c_tail++ & 0x3FFu]; }
static void f_put(const char *s)
{
    size_t n = strlen(s);
    if (fake_out_n + n + 2u < sizeof fake_out) { memcpy(fake_out + fake_out_n, s, n); fake_out_n += n; fake_out[fake_out_n++] = '\n'; fake_out[fake_out_n] = '\0'; }
}
static void f_led(bool on) { if (on != led) fake_led_toggles++; led = on; }
static uint16_t f_moist(void) { return fake_moisture; }
static uint32_t f_stack(void) { return 0u; }                 /* no painting on the PC */
const io_t io_fake = { f_now, f_con, f_put, f_led, f_moist, f_stack };

void fake_type(const char *s) { while (*s) con[c_head++ & 0x3FFu] = *s++; con[c_head++ & 0x3FFu] = '\n'; }
void fake_out_clear(void) { fake_out_n = 0; fake_out[0] = '\0'; }
void fake_reset(uint32_t start_ms) { fake_ms = start_ms; c_head = c_tail = 0; led = false; fake_led_toggles = 0; fake_moisture = 1500; fake_out_clear(); }
