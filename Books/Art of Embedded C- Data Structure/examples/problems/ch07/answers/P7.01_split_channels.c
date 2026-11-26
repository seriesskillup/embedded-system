/* P7.01 — sample answer. Try the problem first! */
#include "../P7.01_split_channels/problem.h"

node_t *list_split_ab(node_t *head)
{
    node_t a = { 0, NULL }, b = { 0, NULL };          /* two dummy heads, on the stack */
    node_t *ta = &a, *tb = &b;
    int is_a = 1;
    while (head != NULL) {
        node_t *nxt = head->next;                      /* save    */
        if (is_a) { ta->next = head; ta = head; }      /* rewire  */
        else      { tb->next = head; tb = head; }
        head = nxt;  is_a = !is_a;                     /* advance */
    }
    tb->next = NULL;
    ta->next = b.next;                                 /* join A and B */
    return a.next;
}
