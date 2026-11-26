/* P5.01 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    rb_t r = { .wr = 0xFFFFFFF8u, .rd = 0xFFFFFFF8u };   /* start near the wrap */
    uint8_t b;
    CHECK(!rb_get(&r, &b)); CHECK(rb_count(&r) == 0u);
    for (int i = 0; i < 16; i++) CHECK(rb_put(&r, (uint8_t)(i + 1)));
    CHECK(!rb_put(&r, 99)); CHECK(rb_count(&r) == 16u);
    CHECK(rb_get(&r, &b) && b == 1); CHECK(rb_put(&r, 17));
    for (int i = 2; i <= 17; i++) CHECK(rb_get(&r, &b) && b == i);
    CHECK(!rb_get(&r, &b)); CHECK(rb_count(&r) == 0u);
    return check_report("P5.01");
}
