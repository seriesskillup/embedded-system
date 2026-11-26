/* Chapter 12 project — the fake port (see io_fake.h). */
#include <string.h>
#include "io_fake.h"

uint32_t fake_ms;
char     fake_out[1 << 18];
static size_t out_n;
static char con[1 << 14]; static size_t c_head, c_tail;

static uint32_t f_now(void) { return fake_ms; }
static int f_con(void) { return c_head == c_tail ? -1 : con[c_tail++ % sizeof con]; }
static void f_put(const char *s)
{
    size_t n = strlen(s);
    if (out_n + n + 2u < sizeof fake_out) { memcpy(fake_out + out_n, s, n); out_n += n; fake_out[out_n++] = '\n'; fake_out[out_n] = '\0'; }
}
const io_t io_fake = { f_now, f_con, f_put };

void fake_reset(uint32_t start_ms) { fake_ms = start_ms; c_head = c_tail = 0; fake_out_clear(); }
void fake_type(const char *s) { while (*s) con[c_head++ % sizeof con] = *s++; con[c_head++ % sizeof con] = '\n'; }
void fake_run(meshgw_t *g, uint32_t ms) { for (uint32_t i = 0; i < ms; i++) { fake_ms++; mesh_gw_poll(g); } if (ms == 0u) mesh_gw_poll(g); }
void fake_out_clear(void) { out_n = 0; fake_out[0] = '\0'; }
