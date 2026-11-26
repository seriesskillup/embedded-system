/* P4.08 — sample answer. Try the problem first! */
#include "../P4.08_ownership_check/problem.h"

int check_owners(const access_t *acc, int n, uint8_t *flags, int nvars)
{
    for (int v = 0; v < nvars; v++) {
        bool wr[2] = { false, false }, wr_open[2] = { false, false }, rmw_open[2] = { false, false };
        bool rd_open[2] = { false, false }; uint8_t size = 0;
        for (int i = 0; i < n; i++) {
            if (acc[i].var != v) continue;
            int c = acc[i].ctx; bool open = !acc[i].protected_;
            if (acc[i].size > size) size = acc[i].size;
            if (acc[i].kind != A_READ) { wr[c] = true; if (open) wr_open[c] = true; }   /* WRITE or RMW */
            if (acc[i].kind == A_RMW && open) rmw_open[c] = true;
            if (acc[i].kind != A_WRITE && open) rd_open[c] = true;                         /* READ or RMW */
        }
        uint8_t f = 0;
        if (wr[CX_MAIN] && wr[CX_ISR] && (wr_open[CX_MAIN] || wr_open[CX_ISR])) f |= R1;
        if (rmw_open[CX_MAIN] && wr[CX_ISR]) f |= R2;
        if (size > 4u && ((wr[CX_ISR] && rd_open[CX_MAIN]) || (wr[CX_MAIN] && rd_open[CX_ISR]))) f |= R3;
        flags[v] = f;
    }
    int bad = 0;
    for (int v = 0; v < nvars; v++) bad += flags[v] != 0;
    return bad;
}
