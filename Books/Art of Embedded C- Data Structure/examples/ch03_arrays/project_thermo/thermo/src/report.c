/* Chapter 3 project — report (see report.h). */
#include "report.h"
#include "arrays.h"
#include "stats.h"

size_t dC_to_text(char *buf, size_t cap, int16_t t_dC)
{
    char tmp[8];                                         /* "-3276.8" has 7 characters */
    size_t n = 0;
    uint32_t v = (t_dC < 0) ? (uint32_t)(-(int32_t)t_dC) : (uint32_t)t_dC;
    tmp[n++] = (char)('0' + v % 10u);  v /= 10u;         /* the tenths digit first */
    tmp[n++] = '.';
    do { tmp[n++] = (char)('0' + v % 10u); v /= 10u; } while (v != 0u);
    if (t_dC < 0) tmp[n++] = '-';
    if (n + 1u > cap) return 0u;                         /* no room: write nothing */
    for (size_t i = 0; i < n; i++) buf[i] = tmp[n - 1u - i];
    buf[n] = '\0';
    return n;
}

void text_start(text_t *t, char *buf, size_t cap)
{
    t->buf = buf;  t->cap = cap;  t->len = 0u;  t->cut = false;
    if (cap > 0u) buf[0] = '\0';
}

void text_add(text_t *t, const char *s)
{
    while (*s != '\0') {
        if (t->len + 1u >= t->cap) { t->cut = true; return; }   /* keep room for '\0' */
        t->buf[t->len++] = *s++;
    }
    t->buf[t->len] = '\0';
}

void text_u32(text_t *t, uint32_t v)
{
    char d[11];
    if (u32_to_dec(d, sizeof d, v) == 0u) { t->cut = true; return; }
    text_add(t, d);
}

void text_dC(text_t *t, int16_t t_dC)
{
    char d[8];
    if (dC_to_text(d, sizeof d, t_dC) == 0u) { t->cut = true; return; }
    text_add(t, d);
}

static void range_line(const history_t *h, const char *label, uint32_t n_last, void (*out)(const char *))
{
    char buf[80];
    text_t t;
    stats_t s;
    stats_last(h, n_last, &s);
    text_start(&t, buf, sizeof buf);
    text_add(&t, label);
    text_add(&t, "avg ");    text_dC(&t, s.avg);
    text_add(&t, "  min ");  text_dC(&t, s.min);
    text_add(&t, "  max ");  text_dC(&t, s.max);
    text_add(&t, " C  (");   text_u32(&t, s.n);  text_add(&t, " samples)");
    out(buf);
}

void report_print(const history_t *h, uint32_t out_of_range_s, void (*out)(const char *line))
{
    char buf[80];
    text_t t;
    text_start(&t, buf, sizeof buf);
    if (history_len(h) == 0u) { out("no samples yet"); return; }
    text_add(&t, "t = ");  text_u32(&t, h->count);  text_add(&t, " s   now ");
    text_dC(&t, history_at(h, 0u));  text_add(&t, " C");
    if (out_of_range_s != 0u) { text_add(&t, "   out of range: ");  text_u32(&t, out_of_range_s);  text_add(&t, " s"); }
    out(buf);
    range_line(h, "last  1 min: ", 60u, out);
    range_line(h, "last 10 min: ", 600u, out);
    range_line(h, "last  1 h:   ", HIST_N, out);
}
