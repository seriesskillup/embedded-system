/* Chapter 5 project — the gateway's receive path, first half (reference solution), XIAO SAMD21.
 * Bench (Figure 1.2 of the book): pc/field.py plays the radio module and 16 soil nodes; its packets reach Serial1 (D7 = RX)
 * through a USB-to-serial adapter at 115 200 baud. The Serial Monitor (USB, 115 200 baud) shows one PKT line per
 * packet and the REPORT every 10 s; type `busy 5` or `busy 20` to keep the main loop away for that many ms (the
 * ring must hold the bytes), `log` for the newest 16 events, `stat` for the counters now.
 * The receive interrupt: on the XIAO, the UART interrupt of Serial1 belongs to the Arduino core. So the bench kit's
 * timer interrupt (TC3) plays it: every 87 us, one byte time at 115 200 baud, it takes at most one byte from Serial1
 * and gives it to rxp_isr_byte, the producer of the ring. D9 is high during each rxp_poll().
 * No RTOS: one main loop; the logic is src/rxp.c, the same C as in the host harness (../host).
 */
#include <AecBench.h>
#include "src/rxp.h"

extern "C" const io_t io_xiao;
static rxp_t g;
#define MINUTE_MS 1000u                        /* on the bench one second stands for one minute; 60000u in the field */
#define PROBE_PIN 9

static void rx_tick(void)                      /* interrupt context: the producer */
{
    int c = Serial1.read();
    if (c >= 0) rxp_isr_byte(&g, (uint8_t)c, millis());
}

void setup(void)
{
    Serial.begin(115200);
    Serial1.begin(115200);
    pinMode(PROBE_PIN, OUTPUT);
    pinMode(LED_BUILTIN, OUTPUT);
    while (!Serial && millis() < 3000) { }
    rxp_init(&g, &io_xiao, MINUTE_MS);
    bench_timer_start(87u, rx_tick);
    Serial.println("receive path ready: busy <ms>, log, stat");
}

void loop(void)
{
    digitalWrite(PROBE_PIN, HIGH);
    rxp_poll(&g);
    digitalWrite(PROBE_PIN, LOW);
}
