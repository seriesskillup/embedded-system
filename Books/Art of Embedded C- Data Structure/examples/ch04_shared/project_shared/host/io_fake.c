/* Chapter 4 project — the fake port (see io_fake.h). */
#include <string.h>
#include "io_fake.h"

shd_t   *fake_g;
char     fake_out[1 << 20];
size_t   fake_out_n;
uint32_t fake_sent, fake_bad, fake_sent_bytes, fake_every_ms;
uint64_t fake_len_sum[1 << 16];
uint32_t fake_bad_sum[1 << 16];
static uint32_t ticks, cyc;
static char con[256]; static size_t c_head, c_tail;

static uint32_t f_cycles(void) { return cyc += 7u; }
static int f_con(void) { return c_head == c_tail ? -1 : con[c_tail++ & 0xFFu]; }
static void f_put(const char *s)
{
    size_t n = strlen(s);
    if (fake_out_n + n + 2u < sizeof fake_out) { memcpy(fake_out + fake_out_n, s, n); fake_out_n += n; fake_out[fake_out_n++] = '\n'; fake_out[fake_out_n] = '\0'; }
}

static void fake_isr(void)                     /* one tick; a packet on the radio's schedule */
{
    shd_tick_isr(fake_g);
    ticks++;
    bool burst = shd_in_burst(fake_g);
    if (burst || (fake_every_ms != 0u && ticks % fake_every_ms == 0u)) {
        uint32_t k = fake_sent + 1u;                         /* packet k: 12 ... 26 bytes, a bad CRC when k % 20 == 0 */
        uint8_t p[MAIL_MAX], n = (uint8_t)(12u + k % 15u);
        bool ok = k % 20u != 0u;
        p[0] = n; for (uint8_t i = 1; i < n; i++) p[i] = (uint8_t)k;
        fake_sent = k; fake_sent_bytes += n; if (!ok) fake_bad++;
        if (k < (1u << 16)) { fake_len_sum[k] = fake_len_sum[k - 1u] + n; fake_bad_sum[k] = fake_bad_sum[k - 1u] + !ok; }
        shd_rx_isr(fake_g, p, n, ok);
    }
}

static void f_busy(uint32_t ms) { for (uint32_t i = 0; i < ms; i++) fake_isr(); }   /* the main loop is away */
const io_t io_fake = { f_cycles, f_con, f_put, f_busy };

void fake_reset(shd_t *g, uint32_t every_ms)
{
    fake_g = g; fake_every_ms = every_ms; fake_sent = fake_bad = fake_sent_bytes = 0; ticks = 0; cyc = 0;
    c_head = c_tail = 0; fake_out_clear();
    irq_model_reset(fake_isr, 0u, 0u);
}
void fake_type(const char *s) { while (*s) con[c_head++ & 0xFFu] = *s++; con[c_head++ & 0xFFu] = '\n'; }
void fake_run(uint32_t ms) { for (uint32_t i = 0; i < ms; i++) { fake_isr(); shd_poll(fake_g); shd_poll(fake_g); } }
void fake_run_preempt(uint32_t ms, uint32_t every_points)
{
    irq_model_reset(fake_isr, 1u, every_points);
    while (g_irq.fired < ms) { shd_poll(fake_g); PREEMPT(); }   /* the PREEMPT() is the rest of the main loop */
    irq_model_reset(fake_isr, 0u, 0u);
}
void fake_out_clear(void) { fake_out_n = 0; fake_out[0] = '\0'; }
