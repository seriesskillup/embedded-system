/* P9.06 — tests. Build and run:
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
    hwheel_t w; hw_init(&w); uint8_t f[32];
    CHECK(hw_add(&w, 3, 1) && hw_add(&w, 20, 2));
    int at1 = -1, at2 = -1;
    for (int t = 1; t <= 25; t++) { size_t n = hw_tick(&w, f, 32); for (size_t i = 0; i < n; i++) { if (f[i] == 1) at1 = t; if (f[i] == 2) at2 = t; } }
    CHECK(at1 == 3 && at2 == 20);
    uint32_t s = 21u;
    for (int trial = 0; trial < 500; trial++) {
        hw_init(&w); uint32_t due[32]; bool live[32] = { false }; int fired_n = 0, added = 0;
        for (uint32_t t = 0; t < 400; t++) {
            s = s * 1664525u + 1013904223u;
            if ((s >> 29) < 3) { uint8_t id = (uint8_t)((s >> 8) % 32u);
                if (!live[id]) { uint32_t d = 1u + (s >> 16) % 63u; CHECK(hw_add(&w, d, id)); due[id] = w.now + d; live[id] = true; added++; } }
            size_t n = hw_tick(&w, f, 32);
            for (size_t i = 0; i < n; i++) { CHECK(live[f[i]] && due[f[i]] == w.now); live[f[i]] = false; fired_n++; }
        }
        for (int k = 0; k < 64; k++) { size_t n = hw_tick(&w, f, 32); for (size_t i = 0; i < n; i++) { CHECK(live[f[i]] && due[f[i]] == w.now); live[f[i]] = false; fired_n++; } }
        CHECK(fired_n == added);
    }
    return check_report("P9.06");
}
