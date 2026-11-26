/* P3.03 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    uint32_t r = 5u;
    for (int t = 0; t < 5000; t++) {
        uint32_t a[40], b[20], ref[40];
        size_t na = (size_t)(t % 21), nb = (size_t)((t / 21) % 21), m = 0, i = 0, j = 0;
        uint32_t v = 0;
        for (size_t k = 0; k < na; k++) { r = r * 1664525u + 1013904223u; v += r >> 29; a[k] = v; }
        v = 0;
        for (size_t k = 0; k < nb; k++) { r = r * 1664525u + 1013904223u; v += r >> 29; b[k] = v; }
        while (i < na || j < nb) ref[m++] = (j >= nb || (i < na && a[i] <= b[j])) ? a[i++] : b[j++];
        merge_logs(a, na, b, nb);
        int same = 1;
        for (size_t k = 0; k < na + nb; k++) if (a[k] != ref[k]) same = 0;
        CHECK(same);
    }
    return check_report("P3.03");
}
