/* Chapter 7 project — the gateway's packet pool, its receive queue and its timers (reference solution),
 * XIAO SAMD21. Bench (Figure 1.2 of the book): pc/field.py plays the radio module and 16 soil nodes; its packets reach
 * Serial1 (D7 = RX) through a USB-to-serial adapter at 115 200 baud. The Serial Monitor (USB, 115 200 baud)
 * shows one PKT line per packet and the REPORT every 10 s; type `hold 3000` to stop the consumer for 3 s (the
 * pool fills, and the report shows the low-water mark), `hold 0` to cancel the hold, `stat` for the report now.
 * The user LED blinks once a second (a timer of the list). D9 is high during each rxq_poll().
 * No RTOS: one main loop; the logic is src/rxq.c, the same C as in the host harness (../host).
 */
#include <Arduino.h>
#include "src/rxq.h"

extern "C" const io_t io_xiao;
static rxq_t g;
#define MINUTE_MS 1000u                        /* on the bench one second stands for one minute; 60000u in the field */
#define PROBE_PIN 9

void setup(void)
{
    Serial.begin(115200);
    Serial1.begin(115200);
    pinMode(PROBE_PIN, OUTPUT);
    pinMode(LED_BUILTIN, OUTPUT);
    while (!Serial && millis() < 3000) { }
    rxq_init(&g, &io_xiao, MINUTE_MS);
    Serial.println("receive queue ready: hold <ms>, stat");
}

void loop(void)
{
    digitalWrite(PROBE_PIN, HIGH);
    rxq_poll(&g);
    digitalWrite(PROBE_PIN, LOW);
}
