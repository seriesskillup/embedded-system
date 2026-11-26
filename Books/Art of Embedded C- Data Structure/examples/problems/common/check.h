/* Art of Embedded C — a tiny test kit for the practice problems (host, C17). */
#ifndef CHECK_H
#define CHECK_H
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

static int check_pass, check_fail;
#define CHECK(cond) do { if (cond) check_pass++; else { check_fail++; \
    if (check_fail <= 5) printf("  FAIL line %d: %s\n", __LINE__, #cond); } } while (0)

static inline int ref_popcount(uint32_t x) { int n = 0; while (x) { n += (int)(x & 1u); x >>= 1; } return n; }

static inline int check_report(const char *id)
{
    if (check_fail == 0) printf("%s: all %d checks passed\n", id, check_pass);
    else                 printf("%s: %d of %d checks FAILED\n", id, check_fail, check_pass + check_fail);
    return check_fail ? 1 : 0;
}
#endif
