/* Chapter 6 project — the gateway's settings console and its dry-spell watch (§6.6):
 * a settings tree in flash, printed with an explicit stack (§6.4); set and undo with an undo stack that forgets
 * its oldest entry (§6.2); one reading of the reference sensor per minute, and a monotonic stack that reports
 * every dry spell when it ends (§6.3). */
#ifndef CFG_H
#define CFG_H
#include <stdbool.h>
#include <stdint.h>
#include "io.h"
#include "stacks.h"

/* the wrap-safe "earlier than" of Chapter 5 (§5.1.3) */
static inline bool time_before_ms(uint32_t a, uint32_t b) { return (int32_t)(a - b) < 0; }
#ifdef __cplusplus
extern "C" {
#endif

enum { S_CHANNEL, S_POWER, S_PERIOD, S_LEVEL, S_SPELL, S_TIMEOUT, S_COUNT };   /* the settings */
#define SPELL_N   64u                       /* open readings kept: a power of 2; one hour of minutes */
#define CFG_LINE_MAX 40u
#define CFG_BEAT_MS  500u

typedef struct { uint32_t minute; uint16_t value; } open_t;   /* a reading still waiting for a wetter one */

typedef struct {
    const io_t *io;
    uint32_t minute_ms;
    int16_t val[S_COUNT];                   /* the settings in RAM; the tree and the limits are in flash */
    undo_stack_t undo;                      /* §6.2 */
    open_t open[SPELL_N]; uint32_t top, bottom;   /* §6.3: a monotonic stack on a ring: forgets its oldest */
    uint32_t minute, forgotten, depth_max, spells;
    uint32_t next_read_at, beat_at; bool led;
    char line[CFG_LINE_MAX]; uint8_t len;
} cfg_t;

extern const menu_t cfg_root;               /* the settings tree */
void cfg_init(cfg_t *g, const io_t *io, uint32_t minute_ms);
void cfg_command(cfg_t *g, const char *line);   /* Chapter 13: one console line (show, set, undo, spell) */
int16_t cfg_get(const cfg_t *g, int id);    /* Chapter 13: the value of a setting (S_LEVEL, S_PERIOD, S_TIMEOUT ...) */
void cfg_reading(cfg_t *g, uint16_t value); /* one reading (the minute timer calls it; the harness too) */
#ifdef __cplusplus
}
#endif
#endif
