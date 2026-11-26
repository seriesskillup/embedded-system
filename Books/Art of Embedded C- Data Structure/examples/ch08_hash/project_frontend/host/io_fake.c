/* Chapter 8 project — the fake port (see io_fake.h). */
#include <string.h>
#include "io_fake.h"

uint32_t fake_ms;
char     fake_lines[64][160];
int      fake_nlines;
uint8_t  fake_flash[2][CFG_ROW];
int      fake_cut_after = -1;
int      fake_writes;

static uint32_t f_now(void) { return fake_ms; }
static void f_put(const char *s) { strncpy(fake_lines[fake_nlines % 64], s, 159); fake_lines[fake_nlines % 64][159] = '\0'; fake_nlines++; }
static void f_read(uint8_t copy, uint8_t *buf) { memcpy(buf, fake_flash[copy], CFG_ROW); }
static bool f_write(uint8_t copy, const uint8_t *buf)
{
    fake_writes++;
    memset(fake_flash[copy], 0xFF, CFG_ROW);                 /* the erase */
    int n = (fake_cut_after >= 0 && fake_cut_after < (int)CFG_ROW) ? fake_cut_after : (int)CFG_ROW;
    memcpy(fake_flash[copy], buf, (size_t)n);                /* the write, maybe stopped by a power cut */
    bool done = n == (int)CFG_ROW;
    fake_cut_after = -1;
    return done;
}

const io_t io_fake = { f_now, f_put, f_read, f_write, NULL };   /* no Chapter 9 hook */

void fake_reset(void)
{
    fake_ms = 0u; fake_nlines = 0; fake_writes = 0; fake_cut_after = -1;
    memset(fake_flash, 0xFF, sizeof fake_flash);
}

const char *fake_last(void) { return fake_nlines ? fake_lines[(fake_nlines - 1) % 64] : ""; }
