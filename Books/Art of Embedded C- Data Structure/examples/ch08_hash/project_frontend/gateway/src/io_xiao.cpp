/* Chapter 8 project — the port on the XIAO SAMD21 (see io.h).
 * The two copies of the node list are two rows of the SAMD21's own flash (256 bytes each), written with the
 * NVM controller (NVMCTRL): erase the row, then write its 4 pages of 64 bytes (SAMD21 data sheet, "NVMCTRL").
 */
#include <Arduino.h>
#include <string.h>
#include "io.h"

__attribute__((aligned(256))) static const uint8_t cfg_rows[2][CFG_ROW] = { { 0 } };   /* in flash; 0 = no valid copy yet */

static uint32_t x_now(void) { return millis(); }
static void     x_put(const char *s) { Serial.println(s); }

static void x_read(uint8_t copy, uint8_t *buf)
{
    const volatile uint8_t *src = cfg_rows[copy];             /* volatile: the compiler must not assume 0 */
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
    NVMCTRL->CTRLB.bit.MANW = 1;                              /* write a page only on the WP command */
    NVMCTRL->STATUS.reg |= NVMCTRL_STATUS_MASK;
    NVMCTRL->ADDR.reg = addr / 2u;                            /* the address in 16-bit words */
    nvm_cmd(NVMCTRL_CTRLA_CMD_ER);                            /* erase the row: every byte becomes 0xFF */
    for (uint32_t page = 0; page < CFG_ROW / 64u; page++) {
        nvm_cmd(NVMCTRL_CTRLA_CMD_PBC);                       /* clear the page buffer */
        volatile uint32_t *dst = (volatile uint32_t *)(addr + page * 64u);
        for (uint32_t w = 0; w < 16u; w++) {                  /* the page buffer takes 32-bit writes */
            const uint8_t *b = buf + page * 64u + w * 4u;
            dst[w] = (uint32_t)b[0] | (uint32_t)b[1] << 8 | (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24;
        }
        NVMCTRL->ADDR.reg = (addr + page * 64u) / 2u;
        nvm_cmd(NVMCTRL_CTRLA_CMD_WP);                        /* write the page */
    }
    uint8_t check[CFG_ROW];
    x_read(copy, check);
    return memcmp(check, buf, CFG_ROW) == 0;                  /* read it back */
}

extern "C" const io_t io_xiao = { x_now, x_put, x_read, x_write, NULL };   /* no Chapter 9 hook */
