/* P4.08 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    uint8_t f[8];
    const access_t a[] = {
        { 0, CX_ISR,  A_RMW,   4, false },  /* count: the interrupt counts ... */
        { 0, CX_MAIN, A_WRITE, 4, false },  /* ... the main loop resets: R1 */
        { 1, CX_ISR,  A_WRITE, 8, false },  /* time64: the tick writes 8 bytes ... */
        { 1, CX_MAIN, A_READ,  8, false },  /* ... the main loop reads it plainly: R3 */
        { 2, CX_ISR,  A_WRITE, 4, false },  /* flags: the interrupt posts ... */
        { 2, CX_MAIN, A_RMW,   4, false },  /* ... the main loop clears a bit with &=: R1 and R2 */
        { 3, CX_ISR,  A_RMW,   4, false },  /* rx_bytes: one writer */
        { 3, CX_MAIN, A_READ,  4, false },  /* a 4-byte load: fine */
        { 4, CX_ISR,  A_WRITE, 16, false }, /* stat: 16 bytes ... */
        { 4, CX_MAIN, A_READ,  16, true },  /* ... copied in a critical section: fine */
        { 5, CX_MAIN, A_WRITE, 4, false },  /* burst_until: the main loop writes ... */
        { 5, CX_ISR,  A_READ,  4, false },  /* ... the interrupt reads: fine */
        { 6, CX_ISR,  A_RMW,   4, false },  /* a counter cleared ... */
        { 6, CX_MAIN, A_WRITE, 4, true },   /* ... in a critical section, but the interrupt's RMW is unprotected: R1 */
        { 7, CX_MAIN, A_WRITE, 8, false },  /* main-only data: no rule */
        { 7, CX_MAIN, A_READ,  8, false },
    };
    int bad = check_owners(a, 16, f, 8);
    CHECK(f[0] == R1);
    CHECK(f[1] == R3);
    CHECK(f[2] == (R1 | R2));
    CHECK(f[3] == 0 && f[4] == 0 && f[5] == 0 && f[7] == 0);
    CHECK(f[6] == R1);
    CHECK(bad == 4);
    const access_t b[] = { { 0, CX_ISR, A_WRITE, 8, false }, { 0, CX_ISR, A_READ, 8, false } };
    CHECK(check_owners(b, 2, f, 1) == 0 && f[0] == 0);       /* one context only */
    return check_report("P4.08");
}
