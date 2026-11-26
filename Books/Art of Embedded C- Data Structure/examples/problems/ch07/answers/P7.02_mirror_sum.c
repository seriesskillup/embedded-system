/* P7.02 — sample answer. Try the problem first! */
#include "../P7.02_mirror_sum/problem.h"

static node_t *reverse(node_t *cur)
{
    node_t *prev = NULL;
    while (cur != NULL) { node_t *nxt = cur->next; cur->next = prev; prev = cur; cur = nxt; }
    return prev;
}

int32_t mirror_max(node_t *head)
{
    node_t *slow = head, *fast = head->next;          /* stop slow at the END of the first half */
    while (fast != NULL && fast->next != NULL) { slow = slow->next; fast = fast->next->next; }
    node_t *second = reverse(slow->next);             /* last gauge first */
    int32_t best = INT32_MIN;
    for (node_t *p = head, *q = second; q != NULL; p = p->next, q = q->next)
        if (p->key + q->key > best) best = p->key + q->key;
    slow->next = reverse(second);                     /* restore the list */
    return best;
}
