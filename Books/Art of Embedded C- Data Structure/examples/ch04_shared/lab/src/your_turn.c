/* Chapter 4 labs — your turn. Write your code in these functions; the labs call them (menu 1 ... 4).
 * The guidelines are in the Lab Manual, Chapter 4. Check them on the PC first: pc/check_your_turn.c. */
#include <string.h>
#include "your_turn.h"

uint16_t cnt16_since_mine(const volatile uint16_t *n, uint16_t *last)
{
    uint16_t now = *n;
    int d = now - *last;                     /* your code: is this right when the counter wraps? */
    *last = now;
    return (uint16_t)(d < 0 ? 0 : d);
}

uint64_t ext_now_mine(ext_t *e, uint32_t now32)
{
    (void)e;
    return now32;                            /* your code: add the high word, counted by the wraps you saw */
}

void rxstat_copy_twice_mine(const rxstat_t *s, rxstat_t *out)
{
    *out = *s;                               /* your code: copy again until two copies agree */
}

bool mail2_isr_put_mine(mail2_t *m, const uint8_t *p, uint8_t n)
{
    return mail_isr_put(&m->slot[0], p, n);  /* your code: use both slots, in turn */
}

uint8_t mail2_take_mine(mail2_t *m, uint8_t *out)
{
    return mail_take(&m->slot[0], out);      /* your code: take them in the same order */
}
