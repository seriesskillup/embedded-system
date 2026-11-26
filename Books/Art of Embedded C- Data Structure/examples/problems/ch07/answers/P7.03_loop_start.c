/* P7.03 — sample answer. Try the problem first! */
#include "../P7.03_loop_start/problem.h"

node_t *loop_start(node_t *head)
{
    node_t *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;  fast = fast->next->next;
        if (slow == fast) {                            /* inside the loop */
            node_t *p = head;
            while (p != slow) { p = p->next; slow = slow->next; }
            return p;                                  /* same distance to the loop start */
        }
    }
    return NULL;                                       /* the list ends: no loop */
}
