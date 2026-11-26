/* Chapter 5 project — the fake port (see io_fake.h). */
#include <string.h>
#include "io_fake.h"

rxp_t   *fake_g;
uint64_t fake_us;
char     fake_out[1 << 21];
size_t   fake_out_n;
uint32_t fake_led_toggles;
#define RQ 0x40000u
static uint8_t radio[RQ]; static uint64_t r_at[RQ]; static size_t r_head, r_tail;   /* bytes and their times */
static char con[256]; static size_t c_head, c_tail;
static bool led;

static uint32_t f_now(void) { return (uint32_t)(fake_us / 1000u); }
static int f_con(void) { return c_head == c_tail ? -1 : con[c_tail++ & 0xFFu]; }
static void f_put(const char *s)
{
    size_t n = strlen(s);
    if (fake_out_n + n + 2u < sizeof fake_out) { memcpy(fake_out + fake_out_n, s, n); fake_out_n += n; fake_out[fake_out_n++] = '\n'; fake_out[fake_out_n] = '\0'; }
}
static void f_led(bool on) { if (on != led) fake_led_toggles++; led = on; }

static void tick(uint64_t until)                 /* the interrupt delivers every byte whose time has come */
{
    while (r_head != r_tail && r_at[r_tail % RQ] <= until) {
        fake_us = r_at[r_tail % RQ];
        rxp_isr_byte(fake_g, radio[r_tail % RQ], f_now());
        r_tail++;
    }
    fake_us = until;
}
static void f_busy(uint32_t ms) { tick(fake_us + 1000u * (uint64_t)ms); }   /* the main loop is away; the interrupt goes on */
const io_t io_fake = { f_now, f_con, f_put, f_led, f_busy };

static uint64_t next_at;                         /* the time of the next byte the radio module sends */
void fake_radio(const uint8_t *b, size_t n)
{
    if (next_at < fake_us + 87u) next_at = fake_us + 87u;
    for (size_t i = 0; i < n; i++) { radio[r_head % RQ] = b[i]; r_at[r_head % RQ] = next_at; next_at += 87u; r_head++; }
}
void fake_pause(uint32_t us) { if (next_at < fake_us) next_at = fake_us; next_at += us; }
int  fake_radio_idle(void) { return r_head == r_tail; }
void fake_type(const char *s) { while (*s) con[c_head++ & 0xFFu] = *s++; con[c_head++ & 0xFFu] = '\n'; }
void fake_run(uint32_t us) { uint64_t end = fake_us + us; while (fake_us < end) { tick(fake_us + 50u < end ? fake_us + 50u : end); rxp_poll(fake_g); } }
void fake_out_clear(void) { fake_out_n = 0; fake_out[0] = '\0'; }
void fake_reset(uint64_t start_us, rxp_t *g) { fake_us = start_us; fake_g = g; r_head = r_tail = c_head = c_tail = 0; next_at = 0; led = false; fake_led_toggles = 0; fake_out_clear(); }
