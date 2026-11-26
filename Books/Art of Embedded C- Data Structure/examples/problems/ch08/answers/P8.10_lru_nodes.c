/* P8.10 — sample answer. Try the problem first! */
#include "../P8.10_lru_nodes/problem.h"

#define SL 16u                                          /* 2 x LRU_CAP slots: load 0.5 */
enum { E = 0, U = 1, D = 2 };
typedef struct { uint32_t id; uint16_t value; uint8_t prev, next; } ent_t;
static ent_t ent[LRU_CAP];                              /* the pool */
static uint8_t n_used, head, tail;                      /* head = most recent; 0xFF = none */
static uint32_t hkey[SL]; static uint8_t hval[SL], hst[SL];

static uint32_t home(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16; return x >> 28; }
static int h_find(uint32_t id)
{
    for (uint32_t s = home(id), p = 0; p < SL && hst[s] != E; p++, s = (s + 1u) & (SL - 1u)) if (hst[s] == U && hkey[s] == id) return (int)s;
    return -1;
}
static void h_put(uint32_t id, uint8_t e)
{
    uint32_t s = home(id);
    while (hst[s] == U) s = (s + 1u) & (SL - 1u);
    hkey[s] = id; hval[s] = e; hst[s] = U;
}
static void h_rebuild(void)                             /* drop the tombstones */
{
    for (uint32_t s = 0; s < SL; s++) hst[s] = E;
    for (uint8_t e = 0; e < n_used; e++) h_put(ent[e].id, e);
}
static void unlink_e(uint8_t e)
{
    if (ent[e].prev != 0xFFu) ent[ent[e].prev].next = ent[e].next; else head = ent[e].next;
    if (ent[e].next != 0xFFu) ent[ent[e].next].prev = ent[e].prev; else tail = ent[e].prev;
}
static void push_front(uint8_t e)
{
    ent[e].prev = 0xFFu; ent[e].next = head;
    if (head != 0xFFu) ent[head].prev = e; else tail = e;
    head = e;
}

void lru_init(void) { n_used = 0; head = tail = 0xFFu; for (uint32_t s = 0; s < SL; s++) hst[s] = E; }

bool lru_get(uint32_t id, uint16_t *value)
{
    int s = h_find(id);
    if (s < 0) return false;
    uint8_t e = hval[s];
    unlink_e(e); push_front(e);
    *value = ent[e].value;
    return true;
}

void lru_put(uint32_t id, uint16_t value)
{
    int s = h_find(id);
    if (s >= 0) { uint8_t e = hval[s]; ent[e].value = value; unlink_e(e); push_front(e); return; }
    uint8_t e;
    if (n_used < LRU_CAP) e = n_used++;
    else {                                              /* drop the least recent */
        e = tail; unlink_e(e);
        int t = h_find(ent[e].id); hst[t] = D;
        int dead = 0; for (uint32_t q = 0; q < SL; q++) dead += hst[q] == D;
        if (dead >= (int)SL / 4) { ent[e].id = id; ent[e].value = value; push_front(e); h_rebuild(); return; }
    }
    ent[e].id = id; ent[e].value = value; push_front(e);
    h_put(id, e);
}
