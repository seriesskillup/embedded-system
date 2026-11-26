/* P7.04 — sample answer. Try the problem first! */
#include "../P7.04_cancel_by_id/problem.h"

valve_timer_t *cancel_by_id(link_t *head, uint8_t id)
{
    for (link_t *p = head; p->next != NULL; p = p->next) {
        valve_timer_t *t = CONTAINER_OF(p->next, valve_timer_t, link);
        if (t->id == id) {
            p->next = t->link.next;                    /* unlink: one pointer changes */
            t->link.next = NULL;
            return t;
        }
    }
    return NULL;
}
