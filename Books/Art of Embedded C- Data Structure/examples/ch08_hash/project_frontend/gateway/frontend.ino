/* Chapter 8 project — the packet front end of the radio gateway (reference solution), XIAO SAMD21.
 * The radio module is played by the PC: pc/send_packets.py sends binary packets through a USB-to-serial
 * adapter (3.3 V) to Serial1 (RX = D7) at 115 200 baud (Figure 1.2 of the book). The record lines, the ACK/NAK answers
 * and the counters go out on the USB serial port (Serial Monitor). Type STAT? there for the counters.
 * The logic (src/frontend.c) is the same C as in the host harness (../host).
 */
#include <Arduino.h>
#include "src/frontend.h"

extern "C" const io_t io_xiao;
static fe_t gw;
#define PROBE_PIN 9                            /* D9: high while one packet is checked and handled */

void setup(void)
{
    Serial.begin(115200);
    Serial1.begin(115200);
    pinMode(PROBE_PIN, OUTPUT);
    while (!Serial && millis() < 3000) { }
    int copy = fe_init(&gw, &io_xiao);
    Serial.println(copy < 0 ? "CFG none: empty node list" : (copy == 0 ? "CFG copy A" : "CFG copy B"));
}

void loop(void)
{
    while (Serial1.available()) {
        uint8_t b = (uint8_t)Serial1.read();
        digitalWrite(PROBE_PIN, HIGH);
        fe_feed(&gw, b);
        digitalWrite(PROBE_PIN, LOW);
    }
    if (Serial.available()) {                  /* "STAT?" on the Serial Monitor */
        String s = Serial.readStringUntil('\n');
        s.trim();
        if (s == "STAT?") fe_put_stats(&gw);
    }
    static uint32_t last = 0;
    if (millis() - last >= 60000u) {           /* once per minute: forget nodes silent for 1 hour */
        last = millis();
        fe_forget_silent(&gw, 3600000u);
    }
}
