/* Chapter 4 project — the port of the gateway's shared data: the only way the logic reaches the hardware.
 * The interrupts are not in the port: the sketch's interrupts call shd_tick_isr() and shd_rx_isr() themselves. */
#ifndef IO_H
#define IO_H
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    uint32_t (*cycles)(void);                       /* a free-running CPU cycle count (it wraps) */
    int      (*console_char)(void);                 /* the next character from the USB console, or -1 */
    void     (*put_line)(const char *s);            /* one text line to USB */
    void     (*busy_ms)(uint32_t ms);               /* slow work in the main loop (the uplink); interrupts go on */
} io_t;
#ifdef __cplusplus
}
#endif
#endif
