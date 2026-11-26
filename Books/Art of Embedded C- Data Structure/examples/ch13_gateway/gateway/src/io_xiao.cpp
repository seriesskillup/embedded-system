/* Chapter 13 — the port of the whole gateway on the XIAO SAMD21 (io.h): the clock, the uplink and the console on
 * USB, the two flash rows of the node list (Chapter 8), the two analog sensors, the stack painting of Chapter 6,
 * and the user LED. */
#include <Arduino.h>
#include <string.h>
#include "gw.h"

__attribute__((aligned(256))) static const uint8_t cfg_rows[2][CFG_ROW] = { { 0 } };   /* in flash; 0 = no valid copy yet */

static uint32_t x_now(void) { return millis(); }
static void     x_put(const char *s)                         /* the uplink: REC, ACK, NAK (the server side reads USB) */
{
    if (s[0] != 'R' || s[1] != 'E' || s[2] != 'C') Serial.println(s);   /* the REC lines would flood the monitor */
}

static void x_read(uint8_t copy, uint8_t *buf)
{
    const volatile uint8_t *src = cfg_rows[copy];
    for (unsigned i = 0; i < CFG_ROW; i++) buf[i] = src[i];
}

static void nvm_cmd(uint32_t cmd)
{
    NVMCTRL->CTRLA.reg = (uint16_t)(NVMCTRL_CTRLA_CMDEX_KEY | cmd);
    while (!NVMCTRL->INTFLAG.bit.READY) { }
}

static bool x_write(uint8_t copy, const uint8_t *buf)
{
    uint32_t addr = (uint32_t)cfg_rows[copy];
    NVMCTRL->CTRLB.bit.MANW = 1;
    NVMCTRL->STATUS.reg |= NVMCTRL_STATUS_MASK;
    NVMCTRL->ADDR.reg = addr / 2u;
    nvm_cmd(NVMCTRL_CTRLA_CMD_ER);
    for (uint32_t page = 0; page < CFG_ROW / 64u; page++) {
        nvm_cmd(NVMCTRL_CTRLA_CMD_PBC);
        volatile uint32_t *dst = (volatile uint32_t *)(addr + page * 64u);
        for (uint32_t w = 0; w < 16u; w++) {
            const uint8_t *b = buf + page * 64u + w * 4u;
            dst[w] = (uint32_t)b[0] | (uint32_t)b[1] << 8 | (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24;
        }
        NVMCTRL->ADDR.reg = (addr + page * 64u) / 2u;
        nvm_cmd(NVMCTRL_CTRLA_CMD_WP);
    }
    uint8_t check[CFG_ROW];
    x_read(copy, check);
    return memcmp(check, buf, CFG_ROW) == 0;
}

static uint16_t x_moisture(void) { return (uint16_t)analogRead(A0); }
static uint16_t x_box(void) { return (uint16_t)analogRead(A1); }

extern "C" char __StackTop, __StackLimit;                     /* from the linker script */
static uint32_t x_stack(void)                                 /* Chapter 6: the deepest the stack went (painting) */
{
    static bool painted;
    char *lo = &__StackLimit, *sp = (char *)__builtin_frame_address(0);
    if (!painted) { for (char *p = lo; p < sp - 64; p++) *p = (char)0xA5; painted = true; return 0u; }
    char *p = lo; while (p < sp && *p == (char)0xA5) p++;
    return (uint32_t)(&__StackTop - p);
}

static size_t x_room(void) { int n = Serial.availableForWrite(); return n > 0 ? (size_t)n : 0u; }
static void   x_con(const char *s, size_t n) { Serial.write((const uint8_t *)s, n); }
static void   x_led(bool on) { digitalWrite(LED_BUILTIN, on ? LOW : HIGH); }   /* the XIAO's user LED is on when LOW */

extern "C" const io_t io_xiao = { x_now, x_put, x_read, x_write, NULL, NULL,   /* gw_init sets the two hooks */
                                  x_moisture, x_box, x_stack, x_room, x_con, x_led };
