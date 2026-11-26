/* P4.02 — sample answer. Try the problem first! */
#include "../P4.02_replay_race/problem.h"

uint32_t replay(uint32_t start, const step_t *steps, int n, uint32_t *lost)
{
    uint32_t mem = start, reg[2] = { 0, 0 }, stores = 0;
    for (int i = 0; i < n; i++) {
        uint32_t *r = &reg[steps[i].ctx];                         /* each context has its own register */
        switch (steps[i].op) {
        case OP_LOAD:  *r = mem; break;
        case OP_ADD:   *r = *r + 1u; break;
        case OP_STORE: mem = *r; stores++; break;
        }
    }
    *lost = stores - (mem - start);                               /* unsigned: right across the wrap */
    return mem;
}
