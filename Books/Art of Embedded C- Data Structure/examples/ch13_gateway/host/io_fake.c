/* Chapter 13 — the fake port (see io_fake.h). */
#include <string.h>
#include "io_fake.h"

uint32_t fake_ms;
size_t   fake_room = 64;
char     fake_out[1u << 17], fake_up[1u << 17];
static size_t out_n, up_n;
uint32_t fake_led_toggles;
uint16_t fake_moisture = 2000, fake_box_adc = 2048;
static uint8_t flash[2][CFG_ROW];
static bool led;

static void add(char *buf, size_t *n, const char *s, size_t k)
{
    if (*n + k + 1u < sizeof fake_out) { memcpy(buf + *n, s, k); *n += k; buf[*n] = '\0'; }
}
static uint32_t f_now(void) { return fake_ms; }
static void     f_put(const char *s) { add(fake_up, &up_n, s, strlen(s)); add(fake_up, &up_n, "\n", 1u); }
static void     f_read(uint8_t copy, uint8_t *buf) { memcpy(buf, flash[copy], CFG_ROW); }
static bool     f_write(uint8_t copy, const uint8_t *buf) { memcpy(flash[copy], buf, CFG_ROW); return true; }
static uint16_t f_moist(void) { return fake_moisture; }
static uint16_t f_box(void) { return fake_box_adc; }
static uint32_t f_stack(void) { return 0u; }
static size_t   f_room(void) { return fake_room; }
static void     f_write_con(const char *s, size_t n) { add(fake_out, &out_n, s, n); }
static void     f_led(bool on) { if (on != led) fake_led_toggles++; led = on; }
const io_t io_fake = { .now_ms = f_now, .put_line = f_put, .flash_read = f_read, .flash_write = f_write,
                       .moisture = f_moist, .box_adc = f_box, .stack_used = f_stack,
                       .con_room = f_room, .con_write = f_write_con, .led = f_led };

void fake_out_clear(void) { out_n = 0; fake_out[0] = '\0'; up_n = 0; fake_up[0] = '\0'; }
void fake_reset(uint32_t start_ms)
{
    fake_ms = start_ms; fake_room = 64; fake_led_toggles = 0; led = false;
    fake_moisture = 2000; fake_box_adc = 2048;
    memset(flash, 0xFF, sizeof flash);
    fake_out_clear();
}
