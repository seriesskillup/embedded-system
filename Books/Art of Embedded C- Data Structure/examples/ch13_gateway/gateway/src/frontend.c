/* Chapter 8 project — the packet front end of the radio gateway (see frontend.h). */
#include "frontend.h"

/* ---- small text helpers: no printf ---- */
static char *put_txt(char *p, const char *s) { while (*s) *p++ = *s++; return p; }
static char *put_u32(char *p, uint32_t v)
{
    char t[10]; int k = 0;
    do { t[k++] = (char)('0' + v % 10u); v /= 10u; } while (v);
    while (k) *p++ = t[--k];
    return p;
}
static char *put_hex32(char *p, uint32_t v)
{
    for (int s = 28; s >= 0; s -= 4) *p++ = "0123456789ABCDEF"[(v >> s) & 0x0Fu];
    return p;
}

static void reply(fe_t *g, const char *what, uint32_t id, int num);

/* ---- the node table ---- */
static int node_find(const fe_t *g, uint32_t id)            /* the node number, or -1 */
{
    uint16_t num;
    return ht_find(&g->ht, id, &num, NULL) ? (int)num : -1;
}

static void table_rebuild(fe_t *g)       /* remove the tombstones: copy the used slots, clear, insert them again */
{
    uint32_t key[HT_SIZE]; uint16_t val[HT_SIZE]; unsigned n = 0, start = 0;
    while (start < HT_SIZE && g->ht.slot[start].state != HT_EMPTY) start++;     /* an empty slot: a chain ends there */
    for (unsigned k = 1; k <= HT_SIZE; k++) {                                    /* slot order, just after it */
        const ht_slot_t *s = &g->ht.slot[(start + k) & (HT_SIZE - 1u)];
        if (s->state == HT_USED) { key[n] = s->key; val[n] = s->value; n++; }
    }
    ht_init(&g->ht);
    for (unsigned i = 0; i < n; i++) (void)ht_insert(&g->ht, key[i], val[i]);   /* in this order, each key lands at or
                                                                                    before its old slot: none can fail */
}

/* ---- the configuration in flash: one row per copy ----
 * [0..1] magic  [2] version  [3] n  [4..7] seq  then n x { id (4 bytes), number (1) }  then the CRC-16 (2, high first) */
static void put32(uint8_t *b, uint32_t v) { b[0] = (uint8_t)v; b[1] = (uint8_t)(v >> 8); b[2] = (uint8_t)(v >> 16); b[3] = (uint8_t)(v >> 24); }
static uint32_t get32(const uint8_t *b) { return (uint32_t)b[0] | (uint32_t)b[1] << 8 | (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24; }

static bool cfg_valid(const uint8_t *row, uint32_t *seq)
{
    if (row[0] != (uint8_t)CFG_MAGIC || row[1] != (uint8_t)(CFG_MAGIC >> 8) || row[2] != CFG_VERSION) return false;
    uint8_t n = row[3];
    if (n > MAX_NODES) return false;
    size_t len = 8u + 5u * n;
    uint16_t c = crc16_ccitt_table(crc16_table, row, len);
    if (row[len] != (uint8_t)(c >> 8) || row[len + 1u] != (uint8_t)c) return false;
    *seq = get32(row + 4);
    return true;
}

static int cfg_load(fe_t *g)
{
    uint8_t row[CFG_ROW];
    uint32_t seq[2]; bool ok[2];
    for (uint8_t c = 0; c < 2u; c++) { g->io->flash_read(c, row); ok[c] = cfg_valid(row, &seq[c]); }
    int use;
    if (ok[0] && ok[1]) use = ((int32_t)(seq[1] - seq[0]) > 0) ? 1 : 0;   /* the newer one (wrap-safe) */
    else if (ok[0]) use = 0;
    else if (ok[1]) use = 1;
    else return -1;                                                     /* first start, or both damaged */
    g->io->flash_read((uint8_t)use, row);
    for (uint8_t i = 0; i < row[3]; i++) {
        const uint8_t *e = row + 8 + 5 * i;
        uint8_t num = e[4];
        if (num >= MAX_NODES) continue;
        g->node[num].id = get32(e); g->node[num].used = 1u;
    }
    g->cfg_seq = seq[use]; g->cfg_copy = (uint8_t)use;
    for (uint8_t k = 0; k < MAX_NODES; k++) {                          /* fill the node table */
        if (!g->node[k].used || ht_insert(&g->ht, g->node[k].id, k) == HT_OK) continue;
        g->node[k].used = 0u; g->st.table_full++;                      /* rare: a chain longer than the bound */
        reply(g, "NAK", g->node[k].id, -1);                            /* reported, never silent: the node joins again */
    }
    return use;
}

bool fe_cfg_save(fe_t *g)
{
    uint8_t row[CFG_ROW];
    for (unsigned i = 0; i < CFG_ROW; i++) row[i] = 0xFFu;
    uint8_t n = 0;
    for (uint8_t k = 0; k < MAX_NODES; k++)
        if (g->node[k].used) { put32(row + 8 + 5 * n, g->node[k].id); row[8 + 5 * n + 4] = k; n++; }
    row[0] = (uint8_t)CFG_MAGIC; row[1] = (uint8_t)(CFG_MAGIC >> 8); row[2] = CFG_VERSION; row[3] = n;
    put32(row + 4, g->cfg_seq + 1u);
    size_t len = 8u + 5u * n;
    uint16_t c = crc16_ccitt_table(crc16_table, row, len);
    row[len] = (uint8_t)(c >> 8); row[len + 1u] = (uint8_t)c;
    uint8_t other = (uint8_t)(g->cfg_copy ^ 1u);                      /* never write the newest copy */
    if (!g->io->flash_write(other, row)) return false;
    g->cfg_copy = other; g->cfg_seq++;
    return true;
}

/* ---- the three packet types: the type byte is the index of a table in flash (§8.2) ---- */
typedef void (*fe_fn)(fe_t *g, const uint8_t *pkt, uint8_t len);

static void reply(fe_t *g, const char *what, uint32_t id, int num)
{
    char line[32], *p = line;
    p = put_txt(p, what); *p++ = ' '; p = put_hex32(p, id);
    if (num >= 0) { *p++ = ' '; p = put_u32(p, (uint32_t)num); }
    *p = '\0';
    g->io->put_line(line);
}

static void on_join(fe_t *g, const uint8_t *pkt, uint8_t len)
{
    (void)len;
    uint32_t id = pkt_id(pkt);
    int num = node_find(g, id);
    if (num < 0) {
        for (uint8_t k = 0; k < MAX_NODES && num < 0; k++) if (!g->node[k].used) num = k;   /* a free number */
        if (num < 0 || ht_insert(&g->ht, id, (uint16_t)num) != HT_OK) {               /* no number, or no slot */
            g->st.table_full++; reply(g, "NAK", id, -1); return;
        }
        g->node[num] = (node_rec_t){ .id = id, .last_ms = g->io->now_ms(), .used = 1u };
        g->st.joined++;
        (void)fe_cfg_save(g);                                       /* joins are rare: save the list */
        if (g->io->on_node) g->io->on_node((uint8_t)num, id, true, 0u);   /* Chapter 9: the housekeeping */
    }
    seqwin_init(&g->node[num].win);                                 /* a node that joins again starts a new count */
    reply(g, "ACK", id, num);
}

static void on_hello(fe_t *g, const uint8_t *pkt, uint8_t len)
{
    (void)len;
    int num = node_find(g, pkt_id(pkt));
    if (num < 0) { g->st.unknown_node++; return; }
    g->node[num].last_ms = g->io->now_ms();
}

static void on_data(fe_t *g, const uint8_t *pkt, uint8_t len)
{
    int num = node_find(g, pkt_id(pkt));
    if (num < 0) { g->st.unknown_node++; return; }                  /* a node of another gateway */
    if (pkt[7] != 7u || len != PKT_HDR + 7u + 2u) { g->st.bad_len++; return; }
    node_rec_t *nd = &g->node[num];
    uint16_t seq = pkt_seq(pkt);
    uint32_t lost = 0; bool resync = false;                         /* Chapter 2's window (§2.3), Chapter 13 */
    seq_result_t r = seqwin_check(&nd->win, seq, &lost, &resync);
    g->st.lost += lost; g->st.resync += resync;
    if (r == SEQ_DUP || r == SEQ_OLD) { g->st.repeat++; return; }   /* a repeat, or too old to tell: drop it */
    if (r == SEQ_LATE) g->st.late++;                                /* late but new: keep it */
    nd->last_ms = g->io->now_ms();
    g->st.ok++;
    char line[48], *p = line;                                       /* REC <num> <seq> <mean> <min> <max> <tips> */
    p = put_txt(p, "REC "); p = put_u32(p, (uint32_t)num); *p++ = ' '; p = put_u32(p, seq);
    for (int i = 0; i < 3; i++) { *p++ = ' '; p = put_u32(p, (uint32_t)(pkt[8 + 2 * i] | pkt[9 + 2 * i] << 8)); }
    *p++ = ' '; p = put_u32(p, pkt[14]); *p = '\0';
    g->io->put_line(line);
    if (g->io->on_node) g->io->on_node((uint8_t)num, nd->id, false, (uint16_t)(pkt[8] | pkt[9] << 8));
}

/* Chapter 13: a mesh report (Chapter 12): heard, fair, poor as three 32-bit sets of vertices, little-endian */
static uint32_t get_le32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static void on_nbr(fe_t *g, const uint8_t *pkt, uint8_t len)
{
    if (pkt[7] != 12u || len != PKT_HDR + 12u + 2u) { g->st.bad_len++; return; }
    uint32_t id = pkt_id(pkt);
    int v = (id == FE_GW_ID) ? 16 : node_find(g, id);              /* vertex 16: the gateway's own radio */
    if (v < 0) { g->st.unknown_node++; return; }
    if (v < 16) g->node[v].last_ms = g->io->now_ms();               /* a report is a sign of life too */
    g->st.mesh++;
    if (g->io->on_mesh) g->io->on_mesh((uint8_t)v, get_le32(pkt + 8), get_le32(pkt + 12), get_le32(pkt + 16));
}

static const fe_fn types[256] = { [PKT_DATA] = on_data, [PKT_HELLO] = on_hello, [PKT_JOIN] = on_join,
                                  [PKT_NBR] = on_nbr };            /* 1 KB of flash */

/* ---- the front end ---- */
int fe_init(fe_t *g, const io_t *io)
{
    uint8_t *b = (uint8_t *)g;
    for (size_t i = 0; i < sizeof *g; i++) b[i] = 0u;
    g->io = io;
    ht_init(&g->ht);
    g->cfg_copy = 1u;                                               /* so that the first save goes to A */
    return cfg_load(g);
}

void fe_packet(fe_t *g, const uint8_t *pkt, uint8_t len)
{
    if (!pkt_crc_ok(pkt, len)) { g->st.bad_crc++; return; }        /* the CRC first: a damaged ID must not be used */
    fe_fn f = types[pkt[0]];
    if (f == NULL) { g->st.unknown_type++; return; }
    f(g, pkt, len);
}

void fe_feed(fe_t *g, uint8_t byte)
{
    uint32_t now = g->io->now_ms();
    if (g->n > 0u && now - g->last_byte_ms > GAP_MS) { g->st.bad_len++; g->n = 0u; }   /* a packet stopped: start again */
    g->last_byte_ms = now;
    g->buf[g->n++] = byte;
    if (g->n == PKT_HDR && g->buf[7] > PKT_MAX_PAY) { g->st.bad_len++; g->n = 0u; return; }
    if (g->n >= PKT_HDR && g->n == PKT_HDR + g->buf[7] + 2u) { fe_packet(g, g->buf, g->n); g->n = 0u; }
}

void fe_forget(fe_t *g, uint8_t num)
{
    if (num >= MAX_NODES || !g->node[num].used) return;
    node_rec_t *nd = &g->node[num];
    (void)ht_remove(&g->ht, nd->id);                                /* leaves a tombstone */
    nd->used = 0u;
    if (g->ht.deleted >= HT_SIZE / 4u) table_rebuild(g);           /* a quarter of the slots are tombstones: rebuild */
}

void fe_forget_silent(fe_t *g, uint32_t max_age_ms)
{
    uint32_t now = g->io->now_ms();
    bool changed = false;
    for (uint8_t k = 0; k < MAX_NODES; k++) {
        node_rec_t *nd = &g->node[k];
        if (!nd->used || now - nd->last_ms <= max_age_ms) continue;
        fe_forget(g, k); changed = true;
    }
    if (changed) (void)fe_cfg_save(g);
}

void fe_put_stats(const fe_t *g)
{
    static const char *const names[8] = { "ok", "bad_crc", "bad_len", "unknown_type", "unknown_node", "repeat", "joined", "table_full" };
    const uint32_t v[8] = { g->st.ok, g->st.bad_crc, g->st.bad_len, g->st.unknown_type,
                            g->st.unknown_node, g->st.repeat, g->st.joined, g->st.table_full };
    char line[160], *p = put_txt(line, "STAT");
    for (int i = 0; i < 8; i++) { *p++ = ' '; p = put_txt(p, names[i]); *p++ = '='; p = put_u32(p, v[i]); }
    *p = '\0';
    g->io->put_line(line);
}
