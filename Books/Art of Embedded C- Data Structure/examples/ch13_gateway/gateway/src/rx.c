/* Chapter 13 — the receive path (see rx.h). */
#include <string.h>
#include "rx.h"

_Static_assert(sizeof(rx_block_t) <= sizeof(pool_block_t), "a packet must fit in one block of the pool");

static void event(rx_t *r, uint32_t t, uint8_t code, uint16_t arg) { ev_t e = { t, code, 0u, arg }; (void)ev_put(&r->log, &e); }

void rx_init(rx_t *r, uint32_t now_ms)
{
    memset(r, 0, sizeof *r);
    r->last_byte_ms = now_ms;
    pool_init(&r->pool);
    fifo_init(&r->queue);
    ev_init(&r->log, EV_OVERWRITE);                               /* keep the newest events */
    event(r, now_ms, RXE_BOOT, 0u);
}

/* ---- the producer: the radio interrupt (§5.2): it never waits and never calls the main loop's code ---- */
void rx_isr_byte(rx_t *r, uint8_t b, uint32_t now_ms)
{
    cnt_isr_add(&r->bytes_in, 1u);                                /* §4.2: one writer */
    uint16_t entry = b;
    if (now_ms - r->last_byte_ms > RX_GAP_MS) entry |= RX_START;  /* the pause, kept in the entry */
    if (r->hole) entry |= RX_HOLE;                                /* so is the loss */
    r->last_byte_ms = now_ms;
    uint32_t wr = r->wr;
    if (wr - r->rd == RX_N) {                                     /* full: drop, count, log once per burst */
        r->drops++; r->hole = true;
        if (!r->full_logged) { r->full_logged = true; event(r, now_ms, RXE_FULL, (uint16_t)r->drops); }
        return;
    }
    r->buf[wr & (RX_N - 1u)] = entry;                             /* 1. the data */
    COMPILER_BARRIER();
    r->wr = wr + 1u;                                              /* 2. publish (§4.5, §5.2) */
    r->hole = false;
}

/* ---- the consumer: entries -> packets -> pool blocks -> the queue ---- */
static void store(rx_t *r, uint32_t t)
{
    rx_block_t *b = (rx_block_t *)pool_alloc(&r->pool);           /* O(1); NULL when all blocks wait */
    if (b == NULL) { r->pool_full++; event(r, t, RXE_POOL_FULL, (uint16_t)r->pool_full); return; }
    b->len = r->n;
    memcpy(b->data, r->pkt, r->n);
    fifo_push(&r->queue, &b->link);                               /* O(1) at the tail */
    r->packets++;
}

static void feed(rx_t *r, uint16_t e, uint32_t t)
{
    r->bytes++;
    if ((e & (RX_START | RX_HOLE)) && r->n > 0u) { r->cut++; event(r, t, RXE_CUT, r->n); r->n = 0; }   /* cut short */
    if (e & RX_HOLE) { r->skip = !(e & RX_START); if (r->skip) return; }   /* the middle of a packet: wait for a pause */
    else if (e & RX_START) r->skip = false;
    if (r->skip) return;
    r->pkt[r->n++] = (uint8_t)e;
    if (r->n == PKT_HDR && r->pkt[7] > PKT_MAX_PAY) { r->bad_len++; event(r, t, RXE_BAD_LEN, r->pkt[7]); r->n = 0; return; }
    if (r->n >= PKT_HDR && r->n == PKT_HDR + r->pkt[7] + 2u) { store(r, t); r->n = 0; }
}

void rx_poll(rx_t *r, uint32_t now_ms)
{
    uint32_t wr = r->wr, rd = r->rd;                              /* one read of wr: the entries up to it are complete */
    COMPILER_BARRIER();
    if (wr - rd > r->fill_max) r->fill_max = wr - rd;
    while (rd != wr) { feed(r, r->buf[rd & (RX_N - 1u)], now_ms); rd++; COMPILER_BARRIER(); r->rd = rd; }
    if (r->full_logged && wr - r->rd < RX_N / 2u) r->full_logged = false;   /* the next burst may log again */
}

uint8_t rx_take(rx_t *r, uint32_t now_ms, uint8_t *out)
{
    if (r->held && (int32_t)(now_ms - r->hold_until) >= 0) r->held = false;   /* the hold is over (wrap-safe) */
    if (r->held) return 0;
    link_t *l = fifo_pop(&r->queue);
    if (l == NULL) return 0;
    rx_block_t *b = CONTAINER_OF(l, rx_block_t, link);
    uint8_t n = b->len;
    memcpy(out, b->data, n);
    (void)pool_free(&r->pool, b);                                 /* the block goes back: the pool owns it again */
    return n;
}

void rx_hold(rx_t *r, uint32_t now_ms, uint32_t ms)
{
    r->held = ms > 0u; r->hold_until = now_ms + ms;
    event(r, now_ms, RXE_HOLD, (uint16_t)(ms > 65535u ? 65535u : ms));
}
