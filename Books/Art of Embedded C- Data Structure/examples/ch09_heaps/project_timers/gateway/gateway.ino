/* Chapter 9 project — the gateway's timer service (reference solution), XIAO SAMD21.
 * Bench (Figure 1.2 of the book): pc/field.py plays the radio module and 16 soil nodes; its packets reach Serial1 (D7 = RX)
 * through a USB-to-serial adapter at 115 200 baud. The Serial Monitor (USB, 115 200 baud) shows the REPORT line every
 * 10 s, FORGET when a node has been silent for 60 s, and REMOVED when you type r and a node ID (in hex) + Enter.
 * The user LED blinks once a second (a timer of the heap). D9 is high while a byte or a timer is handled.
 * No RTOS: one main loop and two interrupts (the 1 ms tick and the UART receive); the logic is src/gw.c, the same C
 * as in the host harness (../host).
 */
#include <Arduino.h>
#include "src/gw.h"

extern "C" const io_t io_xiao;
extern "C" void led_xiao(bool on);
static gw_t gw;
#define MINUTE_MS 1000u                        /* on the bench one second stands for one minute; 60000u in the field */
#define PROBE_PIN 9

void setup(void)
{
    Serial.begin(115200);
    Serial1.begin(115200);
    pinMode(PROBE_PIN, OUTPUT);
    pinMode(LED_BUILTIN, OUTPUT);
    while (!Serial && millis() < 3000) { }
    int copy = gw_init(&gw, &io_xiao, led_xiao, MINUTE_MS);
    Serial.println(copy < 0 ? "CFG none: empty node list" : (copy == 0 ? "CFG copy A" : "CFG copy B"));
    Serial.println("timer service ready: r <id> removes a node");
}

static char cmd[16]; static uint8_t cmd_n;

static void console(char c)                    /* one tiny command: r <hex id> (the full console is Chapter 10) */
{
    if (c != '\r' && c != '\n') { if (cmd_n < sizeof cmd - 1u) cmd[cmd_n++] = c; return; }
    cmd[cmd_n] = '\0';
    if (cmd_n > 2 && cmd[0] == 'r' && cmd[1] == ' ') {
        uint32_t id = (uint32_t)strtoul(cmd + 2, NULL, 16);
        if (!gw_remove(&gw, id)) Serial.println("no such node");
    }
    cmd_n = 0;
}

void loop(void)
{
    digitalWrite(PROBE_PIN, HIGH);
    while (Serial1.available()) gw_radio_byte(&gw, (uint8_t)Serial1.read());   /* the packets first */
    while (Serial.available()) console((char)Serial.read());
    gw_poll(&gw);                                                               /* every timer that is due */
    digitalWrite(PROBE_PIN, LOW);
    /* Sleep until the next interrupt: the 1 ms tick, a byte from the radio module or from USB. The heap says when
     * the next timer is due (gw_next_deadline); with a 1 ms tick, a plain WFI is enough here (P9.08 goes further). */
    __WFI();
}
