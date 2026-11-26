/* Chapter 12 project — the gateway's mesh table (reference solution), XIAO SAMD21.
 * Bench: pc/field.py plays the 16 soil nodes of a 4 x 4 field and the gateway's own radio: once per period it
 * sends one `nbr <vertex> <heard> <fair> <poor>` line per vertex over USB (in the field these are 'N' packets).
 * The Serial Monitor (USB, 115 200 baud) shows CUT and JOINED lines; type `mesh`, `groups`, `tree`, `route <n>`,
 * `alarm <set hex>` and `why`. field.py --cut 60 puts a barrier between columns 1 and 2 after 60 s.
 * No RTOS: one main loop; the logic is src/mesh.c, the same C as in the host harness (../host).
 */
#include <Arduino.h>
#include "src/mesh.h"

extern "C" const io_t io_xiao;
static meshgw_t g;
#define PERIOD_MS 10000u                       /* a rebuild every 10 s on the bench; every 5 minutes in the field */
#define PROBE_PIN 9

void setup(void)
{
    Serial.begin(115200);
    pinMode(PROBE_PIN, OUTPUT);
    while (!Serial && millis() < 3000) { }
    mesh_gw_init(&g, &io_xiao, PERIOD_MS);
    Serial.println("mesh table ready: nbr, alarm, rebuild, mesh, groups, tree, route <n>, why");
}

void loop(void)
{
    digitalWrite(PROBE_PIN, HIGH);
    mesh_gw_poll(&g);
    digitalWrite(PROBE_PIN, LOW);
}
