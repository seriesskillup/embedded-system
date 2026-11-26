/* Chapter 6 project — the port of the settings console: the only way the logic reaches the hardware (Chapter 1). */
#ifndef IO_H
#define IO_H
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    uint32_t (*now_ms)(void);                       /* a millisecond clock that wraps after 49.7 days */
    int      (*console_char)(void);                 /* the next character from the USB console, or -1 */
    void     (*put_line)(const char *s);            /* one text line to USB */
    void     (*led)(bool on);                       /* the heartbeat LED */
    uint16_t (*moisture)(void);                     /* the gateway's own reference sensor, raw 12-bit (A0) */
    uint32_t (*stack_used)(void);                   /* the deepest stack seen so far (painting), 0 if unknown */
} io_t;
#ifdef __cplusplus
}
#endif
#endif
