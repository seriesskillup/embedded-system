/* Chapter 3 — host-run demo: worst-case comparisons of linear vs binary search, over every key position. */
#include <stdio.h>
#include "arrays.h"

int main(void)
{
    static uint16_t a[4096];
    for (int i = 0; i < 4096; i++) a[i] = (uint16_t)(2 * i);          /* sorted */
    printf("%6s %12s %12s\n", "n", "linear", "binary");
    const size_t sizes[] = {8, 16, 21, 64, 256, 1024, 4096};
    for (size_t k = 0; k < sizeof sizes / sizeof sizes[0]; k++) {
        size_t n = sizes[k];
        uint32_t worst_lin = 0, worst_bin = 0;
        for (uint32_t key = 0; key <= 2u * n + 1u; key++) {          /* every possible position */
            uint32_t cl = 0, cb = 0;
            (void)linear_first_ge(a, n, (uint16_t)key, &cl);
            (void)lower_bound_u16(a, n, (uint16_t)key, &cb);
            if (cl > worst_lin) worst_lin = cl;
            if (cb > worst_bin) worst_bin = cb;
        }
        printf("%6zu %12lu %12lu\n", n, (unsigned long)worst_lin, (unsigned long)worst_bin);
    }
    char buf[11];
    size_t len = u32_to_dec(buf, sizeof buf, 4294967295u);
    printf("u32_to_dec: \"%s\" (%zu chars)\n", buf, len);
    return 0;
}
