/* Chapter 8 — design check for random IDs (Listing 8.4). Host-run.
 * gcc -std=c17 -Wall -Wextra birthday.c -lm -o b && ./b
 */
#include <assert.h>
#include <math.h>
#include <stdio.h>

double p_repeat(double n, double m)            /* exact product form        */
{
    double p_none = 1.0;
    for (double k = 0; k < n; k++) p_none *= (m - k) / m;
    return 1.0 - p_none;
}

int main(void)
{
    const double ns[] = { 16, 50, 100, 200, 300, 500 };
    for (int i = 0; i < 6; i++)
        printf("n = %3.0f, 16-bit IDs: P(repeat) = %.3f\n", ns[i], p_repeat(ns[i], 65536.0));
    printf("n = 300, 32-bit IDs: P(repeat) = 1 in %.0f\n", 1.0 / p_repeat(300, 4294967296.0));
    printf("bits needed for n = 300, p <= 0.001: %.0f\n", ceil(log2(300.0 * 300.0 / (2 * 0.001))));
    assert(p_repeat(300, 4294967296.0) < 1e-3);    /* 32-bit IDs: design is OK   */
    return 0;
}
