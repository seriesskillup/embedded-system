/* Chapter 2 project — the gateway's node bit sets (reference solution), XIAO SAMD21.
 * Bench (Figure 1.2 of the book): pc/field.py plays the radio module and 16 soil nodes; its packets reach Serial1 (D7 = RX)
 * through a USB-to-serial adapter at 115 200 baud; --repeat, --late and --loss add repeated, late and lost packets.
 * The Serial Monitor (USB, 115 200 baud) shows a PERIOD line every 5 s (5 minutes in the field): the nodes heard
 * and the nodes missing; type `heard` for the sets now and `stat` for the counters of the duplicate windows.
 * The bench kit's timer interrupt (TC3) is the 1 ms tick: it posts the event flags (heartbeat, period).
 * No RTOS: one main loop; the logic is src/nodes.c, the same C as in the host harness (../host).
 */
#include <AecBench.h>
#include "src/nodes.h"

extern "C" const io_t io_xiao;
static nodes_t g;
#define MINUTE_MS 1000u                        /* on the bench one second stands for one minute; 60000u in the field */
#define PROBE_PIN 9

static void tick(void) { nodes_tick_isr(&g); } /* interrupt context: posts events, nothing else */

void setup(void)
{
    Serial.begin(115200);
    Serial1.begin(115200);
    pinMode(PROBE_PIN, OUTPUT);
    pinMode(LED_BUILTIN, OUTPUT);
    while (!Serial && millis() < 3000) { }
    nodes_init(&g, &io_xiao, MINUTE_MS);
    bench_timer_start(1000u, tick);
    Serial.println("node bit sets ready: heard, stat");
}

void loop(void)
{
    digitalWrite(PROBE_PIN, HIGH);
    nodes_poll(&g);
    digitalWrite(PROBE_PIN, LOW);
}
