/* Chapter 5 project — the port of the receive path: the only way the logic reaches the hardware (Chapter 1).
 * The receive interrupt is not in the port: the sketch's interrupt calls rxp_isr_byte() itself. */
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
    void     (*busy_ms)(uint32_t ms);               /* slow work in the main loop (the uplink); interrupts go on */
} io_t;
#ifdef __cplusplus
}
#endif
#endif
