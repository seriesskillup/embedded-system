/* P4.06 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

#define E_(c) { EV_ENTER, c }
#define X_(c) { EV_EXIT, c }
int main(void)
{
    uint32_t lat;
    const trace_t a[] = { E_(100), E_(120), X_(150), X_(190), E_(500), X_(520) };
    CHECK(longest_off(a, 6, &lat) == 90u && lat == 105u);
    const trace_t b[] = { E_(0), X_(10), E_(20), E_(25), E_(30), X_(31), X_(32), X_(400) };
    CHECK(longest_off(b, 8, &lat) == 380u && lat == 395u);
    const trace_t c[] = { E_(0xFFFFFF00u), X_(0x40u) };                     /* the cycle count wrapped */
    CHECK(longest_off(c, 2, &lat) == 0x140u);
    CHECK(longest_off(a, 0, &lat) == 0u && lat == 15u);
    const trace_t d[] = { E_(10), E_(20), X_(30), E_(40), X_(50), X_(60) };
    CHECK(longest_off(d, 6, &lat) == 50u);
    return check_report("P4.06");
}
