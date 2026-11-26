/* Chapter 12 project — the port of the mesh table: the only way the logic reaches the hardware. */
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
} io_t;
#ifdef __cplusplus
}
#endif
#endif
