/* Chapter 6 — Stacks (see stacks.h). */
#include "stacks.h"

/* ---- §6.2 the undo stack ---- */
void undo_init(undo_stack_t *u) { u->top = 0u; u->bottom = 0u; u->forgotten = 0u; }

void undo_push(undo_stack_t *u, undo_t e)
{
    if (u->top - u->bottom == UNDO_N) { u->bottom++; u->forgotten++; }   /* full: forget the oldest */
    u->buf[u->top & (UNDO_N - 1u)] = e;                   /* push = write, then top++ */
    u->top++;
}

bool undo_pop(undo_stack_t *u, undo_t *e)
{
    if (u->top == u->bottom) return false;                /* empty */
    u->top--;                                             /* pop = --top, then read */
    *e = u->buf[u->top & (UNDO_N - 1u)];
    return true;
}

/* ---- §6.3 the monotonic stack ---- */
void next_wetter(const uint16_t *x, uint16_t n, uint16_t *wait, uint16_t *scratch)
{
    stack16_t s = { scratch, n, 0u };                     /* holds INDICES; their readings fall upward */
    for (uint16_t i = 0; i < n; i++) {
        wait[i] = 0u;
        uint16_t j;
        while (s.top > 0u && x[i] > x[s.buf[s.top - 1u]]) {
            (void)stk_pop(&s, &j);
            wait[j] = (uint16_t)(i - j);                  /* reading i is the first one wetter than j */
        }
        (void)stk_push(&s, i);                            /* cannot fail: cap = n, one push per index */
    }
}

void next_wetter_back(const uint16_t *x, uint16_t n, uint16_t *wait)
{
    for (uint16_t i = n; i-- > 0u; ) {                    /* the newest reading first */
        uint16_t j = (uint16_t)(i + 1u);
        wait[i] = 0u;
        while (j < n) {
            if (x[j] > x[i]) { wait[i] = (uint16_t)(j - i); break; }   /* the first wetter reading */
            if (wait[j] == 0u) break;                     /* nothing after j beats x[j] >= x[i] */
            j = (uint16_t)(j + wait[j]);                  /* jump over readings that are not wetter than x[j] */
        }
    }
}

/* ---- §6.4 the tree walk with an explicit stack ---- */
bool menu_walk(const menu_t *root, menu_visit_t visit, void *ctx)
{
    const menu_t *stack[MENU_STACK_MAX];                  /* the ancestors of m, fixed size */
    int top = 0;
    const menu_t *m = root;
    while (m != NULL) {
        visit(m, stack, top, ctx);                        /* the depth is the number of ancestors */
        if (m->child != NULL) {                           /* go down: remember where to continue */
            if (top == MENU_STACK_MAX) return false;      /* too deep: report it, write nothing */
            stack[top++] = m;
            m = m->child;
            continue;
        }
        while (m != NULL && m->next == NULL && top > 0) m = stack[--top];   /* go up until a next item exists */
        m = (m != NULL && m != root) ? m->next : NULL;
    }
    return true;
}

static bool seg_is(const char *name, const char *p, size_t n)
{
    size_t k = 0;
    while (k < n && name[k] != '\0' && name[k] == p[k]) k++;
    return k == n && name[k] == '\0';
}

const menu_t *menu_find(const menu_t *root, const char *path)
{
    const menu_t *level = root ? root->child : NULL;      /* the root itself has no name in a path */
    const menu_t *hit = NULL;
    while (*path != '\0') {
        size_t n = 0;
        while (path[n] != '\0' && path[n] != '.') n++;
        for (hit = level; hit != NULL && !seg_is(hit->name, path, n); hit = hit->next) { }
        if (hit == NULL) return NULL;
        path += n;
        if (*path == '.') { path++; level = hit->child; }
    }
    return hit;
}
