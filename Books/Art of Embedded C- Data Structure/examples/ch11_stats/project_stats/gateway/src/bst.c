/* Chapter 10 — Search Trees and Tries: implementations (see bst.h). */
#include "bst.h"

/* ---------------------------------------------------------------- §10.2, §10.3 search trees */
void tree_init(tree_t *t) { t->root = NIL8; t->used = 0u; t->free_head = NIL8; }

static uint8_t new_node(tree_t *t, tkey_t key)
{
    uint8_t i;
    if (t->free_head != NIL8) { i = t->free_head; t->free_head = t->n[i].left; }   /* a removed record first (§7.4) */
    else if (t->used < TPOOL) i = t->used++;
    else return NIL8;
    t->n[i].key = key; t->n[i].left = t->n[i].right = NIL8; t->n[i].num = NIL8;
    return i;
}

static void free_node(tree_t *t, uint8_t i) { t->n[i].left = t->free_head; t->free_head = i; }

bool bst_insert(tree_t *t, tkey_t key)
{
    uint8_t *link = &t->root;
    while (*link != NIL8) {                            /* walk down; remember the link to change */
        tnode_t *x = &t->n[*link];
        if (key == x->key) return false;
        link = (key < x->key) ? &x->left : &x->right;
    }
    uint8_t i = new_node(t, key);
    if (i == NIL8) return false;
    *link = i;
    return true;
}

bool bst_find(const tree_t *t, tkey_t key, uint8_t *steps)
{
    uint8_t i = t->root, s = 0;
    while (i != NIL8) {
        s++;
        if (key == t->n[i].key) { if (steps) *steps = s; return true; }
        i = (key < t->n[i].key) ? t->n[i].left : t->n[i].right;
    }
    if (steps) *steps = s;
    return false;
}

uint8_t bst_index(const tree_t *t, tkey_t key)
{
    uint8_t i = t->root;
    while (i != NIL8 && t->n[i].key != key) i = (key < t->n[i].key) ? t->n[i].left : t->n[i].right;
    return i;
}

bool bst_delete(tree_t *t, tkey_t key)
{
    uint8_t *link = &t->root;
    while (*link != NIL8 && t->n[*link].key != key)
        link = (key < t->n[*link].key) ? &t->n[*link].left : &t->n[*link].right;
    if (*link == NIL8) return false;
    uint8_t gone = *link;
    tnode_t *x = &t->n[gone];
    if (x->left == NIL8)       *link = x->right;       /* 0 or 1 child: splice it out */
    else if (x->right == NIL8) *link = x->left;
    else {                                             /* 2 children: copy the successor's key, delete it */
        uint8_t *sl = &x->right;
        while (t->n[*sl].left != NIL8) sl = &t->n[*sl].left;
        x->key = t->n[*sl].key; x->num = t->n[*sl].num;
        gone = *sl;
        *sl = t->n[*sl].right;
    }
    free_node(t, gone);
    return true;
}

bool bst_next(const tree_t *t, tkey_t after, bool first, tkey_t *out)
{
    uint8_t i = t->root, best = NIL8;                  /* one path down: the last node where we went left */
    while (i != NIL8) {
        if (first || t->n[i].key > after) { best = i; i = t->n[i].left; }
        else i = t->n[i].right;
    }
    if (best == NIL8) return false;
    *out = t->n[best].key;
    return true;
}

uint8_t tree_height(const tree_t *t)
{
    uint8_t q[TPOOL]; size_t head = 0, tail = 0; uint8_t h = 0;
    if (t->root == NIL8) return 0u;
    q[tail++] = t->root;
    while (head < tail) {                              /* one pass of the loop = one level */
        size_t level_end = tail;
        h++;
        while (head < level_end) {
            uint8_t i = q[head++];
            if (t->n[i].left != NIL8)  q[tail++] = t->n[i].left;
            if (t->n[i].right != NIL8) q[tail++] = t->n[i].right;
        }
    }
    return h;
}

size_t tree_right_view(const tree_t *t, tkey_t *out, size_t cap)
{
    uint8_t q[TPOOL]; size_t head = 0, tail = 0, k = 0;
    if (t->root == NIL8) return 0u;
    q[tail++] = t->root;
    while (head < tail) {
        size_t level_end = tail;
        while (head < level_end) {
            uint8_t i = q[head++];
            if (head == level_end && k < cap) out[k++] = t->n[i].key;   /* last node of the level */
            if (t->n[i].left != NIL8)  q[tail++] = t->n[i].left;
            if (t->n[i].right != NIL8) q[tail++] = t->n[i].right;
        }
    }
    return k;
}

size_t tree_inorder(const tree_t *t, tkey_t *out, size_t cap)
{
    uint8_t stack[TPOOL]; size_t top = 0, k = 0;
    uint8_t i = t->root;
    while (i != NIL8 || top > 0u) {
        while (i != NIL8) { stack[top++] = i; i = t->n[i].left; }   /* go left as far as possible */
        i = stack[--top];
        if (k < cap) out[k] = t->n[i].key;
        k++;
        i = t->n[i].right;
    }
    return k;
}

void bst_build_balanced(tree_t *t, const tkey_t *sorted, uint8_t n)
{
    struct { uint8_t lo, hi; uint8_t *link; } st[16];  /* explicit stack: depth <= log2(255) + 1 */
    tree_init(t);
    int top = 0;
    st[top].lo = 0; st[top].hi = n; st[top].link = &t->root; top++;
    while (top > 0) {
        top--;
        uint8_t lo = st[top].lo, hi = st[top].hi; uint8_t *link = st[top].link;
        if (lo >= hi) { *link = NIL8; continue; }
        uint8_t mid = (uint8_t)(lo + (hi - lo) / 2u);
        uint8_t i = new_node(t, sorted[mid]);
        *link = i;
        st[top].lo = lo;                 st[top].hi = mid; st[top].link = &t->n[i].left;  top++;
        st[top].lo = (uint8_t)(mid + 1u); st[top].hi = hi;  st[top].link = &t->n[i].right; top++;
    }
}

/* ---------------------------------------------------------------- §10.4 trie */
void trie_init(trie_t *t) { t->used = 1u; t->n[0].c = 0; t->n[0].child = t->n[0].sibling = NIL8; t->n[0].cmd = NIL8; }

bool trie_add(trie_t *t, const char *w, uint8_t cmd)
{
    uint8_t node = 0;                                   /* node 0 is the root */
    for (; *w; w++) {
        uint8_t *link = &t->n[node].child;
        while (*link != NIL8 && t->n[*link].c != *w) link = &t->n[*link].sibling;
        if (*link == NIL8) {                            /* no child with this letter: add one */
            if (t->used >= TRIE_POOL) return false;
            uint8_t k = t->used++;
            t->n[k].c = *w; t->n[k].child = t->n[k].sibling = NIL8; t->n[k].cmd = NIL8;
            *link = k;
        }
        node = *link;
    }
    t->n[node].cmd = cmd;
    return true;
}

uint8_t trie_lookup_nodes(const trie_node_t *n, const char *s, bool allow_prefix, uint32_t *cmps)
{
    uint8_t node = 0;
    for (; *s; s++) {
        uint8_t k = n[node].child;
        while (k != NIL8) { if (cmps) (*cmps)++; if (n[k].c == *s) break; k = n[k].sibling; }
        if (k == NIL8) return NIL8;                      /* no word continues with this letter */
        node = k;
    }
    if (n[node].cmd != NIL8 || !allow_prefix) return n[node].cmd;
    while (n[node].cmd == NIL8) {                       /* a prefix: unique only if the path does not branch */
        uint8_t k = n[node].child;
        if (k == NIL8 || n[k].sibling != NIL8) return NIL8;
        node = k;
    }
    return (n[node].child == NIL8) ? n[node].cmd : NIL8;   /* a longer word below: ambiguous */
}

uint8_t trie_lookup(const trie_t *t, const char *s, bool allow_prefix, uint32_t *cmps)
{
    return trie_lookup_nodes(t->n, s, allow_prefix, cmps);
}

