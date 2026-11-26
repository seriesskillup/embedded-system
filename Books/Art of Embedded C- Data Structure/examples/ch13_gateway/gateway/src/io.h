/* Chapter 13 — the port of the whole gateway: the only way the logic reaches the hardware (Chapter 1).
 * One struct for every part. Each part uses only the fields it needs: the front end (Chapter 8) the clock, the
 * uplink and the flash; the settings (Chapter 6) the reference sensor and the stack; the box temperature
 * (Chapter 3) its ADC. The interrupts do not go through the port: the sketch calls gw_isr_tick and gw_isr_radio_byte. */
#ifndef IO_H
#define IO_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define CFG_ROW 256u                                  /* one flash row of the SAMD21: 4 pages of 64 bytes */
typedef struct {
    uint32_t (*now_ms)(void);                         /* a millisecond clock that wraps after 49.7 days */
    void     (*put_line)(const char *s);              /* one line to the uplink (the server side, USB) */
    void     (*flash_read)(uint8_t copy, uint8_t *buf);                    /* copy 0 = A, 1 = B: CFG_ROW bytes */
    bool     (*flash_write)(uint8_t copy, const uint8_t *buf);             /* erase the row, then write it */
    /* the gateway sets these for the front end (Chapter 9, Chapter 12): after a join or a new data packet, and
     * after a mesh report ('N' packet) of vertex v (0..15 a node, 16 the gateway's own radio) */
    void     (*on_node)(uint8_t num, uint32_t id, bool joined, uint16_t mean);
    void     (*on_mesh)(uint8_t v, uint32_t heard, uint32_t fair, uint32_t poor);
    /* sensors of the gateway itself */
    uint16_t (*moisture)(void);                       /* the reference soil sensor, raw 12-bit (A0), Chapter 6 */
    uint16_t (*box_adc)(void);                        /* the NTC in the box, raw 12-bit (A1), Chapter 3 */
    uint32_t (*stack_used)(void);                     /* the deepest stack seen so far (painting), 0 if unknown */
    /* the console's terminal (USB) and the LED */
    size_t   (*con_room)(void);                       /* how many bytes the USB buffer takes now */
    void     (*con_write)(const char *s, size_t n);   /* write n <= con_room() bytes; never blocks */
    void     (*led)(bool on);
} io_t;
#ifdef __cplusplus
}
#endif
#endif
