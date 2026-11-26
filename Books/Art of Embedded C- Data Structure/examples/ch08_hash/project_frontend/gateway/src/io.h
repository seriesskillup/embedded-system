/* Chapter 8 project — the port of the packet front end: the only way the logic reaches the hardware (Chapter 1). */
#ifndef IO_H
#define IO_H
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define CFG_ROW 256u                                  /* one flash row of the SAMD21: 4 pages of 64 bytes */
typedef struct {
    uint32_t (*now_ms)(void);                         /* a millisecond clock */
    void     (*put_line)(const char *s);              /* one text line to the server side (USB) */
    void     (*flash_read)(uint8_t copy, uint8_t *buf);                    /* copy 0 = A, 1 = B: CFG_ROW bytes */
    bool     (*flash_write)(uint8_t copy, const uint8_t *buf);             /* erase the row, then write it */
    /* optional, for the housekeeping of Chapter 9 (NULL in Chapter 8): called after a node gets a number
     * (joined = true, mean = 0) and after every new data packet (joined = false, mean = its mean value) */
    void     (*on_node)(uint8_t num, uint32_t id, bool joined, uint16_t mean);
} io_t;
#ifdef __cplusplus
}
#endif
#endif
