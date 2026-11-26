/* Lab 8.1 (§8.2) — the gateway finds the handler of a packet type, three ways:
 * a search over {type, handler} pairs, a switch, and a table of 256 handlers in flash (the type byte is the index).
 * A future version of the protocol has 16 packet types; the cycles are measured for the first type of the list,
 * the last one, and an unknown type (a packet of another protocol on the same radio channel).
 * Then your set of node numbers in one 32-bit word.
 */
#include <AecBench.h>
#include "hashcrc.h"
#include "contrast.h"
#include "your_turn.h"

static volatile uint32_t calls;
static void h(const uint8_t *p, uint8_t n) { (void)p; (void)n; calls++; }

#define NT 16
static const uint8_t types16[NT] = { 'A','B','C','D','E','F','G','H','J','K','L','M','N','P','R','S' };
static type_entry_t list[NT];
static pkt_fn table[256];                                /* in RAM here, so that the lab can fill it */

static pkt_fn by_switch(uint8_t t)
{
    switch (t) {                                         /* the compiler chooses: a jump table or compares */
    case 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G': case 'H':
    case 'J': case 'K': case 'L': case 'M': case 'N': case 'P': case 'R': case 'S': return h;
    default: return NULL;
    }
}

void lab_8_1(void)
{
    for (int i = 0; i < NT; i++) { list[i].type = types16[i]; list[i].fn = h; table[types16[i]] = h; }
    const uint8_t probe[3] = { 'A', 'S', 'Q' };
    static const char *const names[3] = { "first type 'A'", "last type 'S' ", "unknown 'Q'   " };
    bench_println("Lab 8.1: find the handler of a packet type (cycles)");
    for (int k = 0; k < 3; k++) {
        uint8_t t = probe[k]; uint32_t cmps = 0;
        bench_print(names[k]); bench_println("");
        BENCH("  search over 16 pairs  ", g_sink = (uint32_t)(uintptr_t)type_find_linear(list, NT, t, &cmps));
        BENCH("  switch                ", g_sink = (uint32_t)(uintptr_t)by_switch(t));
        BENCH("  table of 256          ", g_sink = (uint32_t)(uintptr_t)table[t]);
    }
    uint32_t heard = 0;
    bench_println("Your turn: the set of nodes heard in this minute, one bit per node number");
    BENCH("  heard_mine(&heard, 7)  ", g_sink = heard_mine(&heard, 7));
    bench_print("  heard = "); bench_print_hex(heard); bench_println("  (bit 7 set: 0x00000080)");
}
