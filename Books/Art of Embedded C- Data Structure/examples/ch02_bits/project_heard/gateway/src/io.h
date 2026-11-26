/* Chapter 2 project — the port of the node bit sets: the only way the logic reaches the hardware (Chapter 1). */
#ifndef IO_H
#define IO_H
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    uint32_t (*now_ms)(void);                       /* a millisecond clock that wraps after 49.7 days */
    int      (*radio_byte)(void);                   /* the next byte from the radio module (Serial1), or -1 */
    int      (*console_char)(void);                 /* the next character from the USB console, or -1 */
    void     (*put_line)(const char *s);            /* one text line to USB */
    void     (*led)(bool on);                       /* the heartbeat LED */
} io_t;
#ifdef __cplusplus
}
#endif
#endif
