/* Chapter 11 project — the gateway's field statistics and the irrigation alarm (reference solution), XIAO SAMD21.
 * Bench (Figure 1.2 of the book): pc/field.py plays the radio module and 16 soil nodes; its packets reach Serial1 (D7 = RX)
 * through a USB-to-serial adapter at 115 200 baud. The Serial Monitor (USB, 115 200 baud) is the technician's
 * console: type list [a b], log, node <id>, remove <id>, save, stat, status, time hh:mm, timers, or their
 * short forms (li, r, sa ...). `stat` now gives the median, the driest 10 % and the driest reading of the last hour;
 * an ALARM line comes when the driest 10 % fall below bin 20, and when they rise again.
 * The user LED blinks once a second (a timer of the heap). D9 is high while a byte, a timer or a command is handled.
 * No RTOS: one main loop and two interrupts (the 1 ms tick and the UART receive); the logic is src/gw.c, the same C
 * as in the host harness (../host).
 */
#include <Arduino.h>
#include "src/gw.h"

extern "C" const io_t io_xiao;
extern "C" const con_io_t con_xiao;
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
    int copy = gw_init(&gw, &io_xiao, &con_xiao, MINUTE_MS);
    Serial.println(copy < 0 ? "CFG none: empty node list" : (copy == 0 ? "CFG copy A" : "CFG copy B"));
    Serial.println("console ready: list log node remove save stat status time timers");
}

void loop(void)
{
    digitalWrite(PROBE_PIN, HIGH);
    while (Serial1.available()) gw_radio_byte(&gw, (uint8_t)Serial1.read());   /* the packets first */
    while (Serial.available()) gw_console_char(&gw, (char)Serial.read());
    gw_poll(&gw);                                                               /* due timers, then output */
    digitalWrite(PROBE_PIN, LOW);
    /* Sleep until the next interrupt: the 1 ms tick, a byte from the radio module or from USB. The heap says
     * when the next timer is due (gw_next_deadline); with a 1 ms tick, a plain WFI is enough here. */
    __WFI();
}
