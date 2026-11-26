/* P4.02 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

#define M_(o) { CTX_MAIN, OP_##o }
#define I_(o) { CTX_ISR, OP_##o }
int main(void)
{
    uint32_t lost;
    const step_t a[] = { M_(LOAD), I_(LOAD), I_(ADD), I_(STORE), M_(ADD), M_(STORE) };
    CHECK(replay(10u, a, 6, &lost) == 11u && lost == 1u);
    const step_t b[] = { M_(LOAD), M_(ADD), M_(STORE), I_(LOAD), I_(ADD), I_(STORE) };
    CHECK(replay(10u, b, 6, &lost) == 12u && lost == 0u);
    const step_t c[] = { M_(LOAD), M_(ADD), I_(LOAD), I_(ADD), I_(STORE), I_(LOAD), I_(ADD), I_(STORE), M_(STORE) };
    CHECK(replay(0u, c, 9, &lost) == 1u && lost == 2u);
    const step_t d[] = { I_(LOAD), I_(ADD), I_(STORE) };
    CHECK(replay(0xFFFFFFFFu, d, 3, &lost) == 0u && lost == 0u);                 /* the wrap is not a loss */
    CHECK(replay(5u, a, 0, &lost) == 5u && lost == 0u);
    return check_report("P4.02");
}
