/* P8.05 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    static const char *const w[8] = { "LED", "LED?", "TEMP?", "STAT?", "RESET", "NODES?", "SAVE", "TIME?" };
    cmd_build(w, 8);
    for (int i = 0; i < 8; i++) CHECK(cmd_find(w[i]) == i);
    CHECK(cmd_find("TEMP") == -1); CHECK(cmd_find("") == -1); CHECK(cmd_find("LEDS") == -1);
    static char buf[16][8]; const char *v[16];
    uint32_t r = 1u;
    for (int trial = 0; trial < 300; trial++) {
        int n = 1 + trial % 16;
        for (int i = 0; i < n; i++) {
            int len = 1 + (int)(r % 6u);
            for (int k = 0; k < len; k++) { r = r * 1664525u + 1013904223u; buf[i][k] = (char)('A' + (r >> 24) % 26u); }
            buf[i][len] = '\0'; buf[i][0] = (char)('A' + i);       /* all different */
            v[i] = buf[i];
        }
        cmd_build(v, n);
        for (int i = 0; i < n; i++) CHECK(cmd_find(v[i]) == i);
        CHECK(cmd_find("a?") == -1);
    }
    return check_report("P8.05");
}
