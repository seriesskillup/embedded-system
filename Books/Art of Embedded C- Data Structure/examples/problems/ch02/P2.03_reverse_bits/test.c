/* P2.03 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    CHECK(reverse8(0x01) == 0x80); CHECK(reverse8(0xB6) == 0x6D); CHECK(reverse8(0x00) == 0x00); CHECK(reverse8(0xFF) == 0xFF);
    for (unsigned b = 0; b < 256; b++) { unsigned r = 0; for (int i = 0; i < 8; i++) if (b & (1u << i)) r |= 0x80u >> i; CHECK(reverse8((uint8_t)b) == r); }
    return check_report("P2.03");
}
