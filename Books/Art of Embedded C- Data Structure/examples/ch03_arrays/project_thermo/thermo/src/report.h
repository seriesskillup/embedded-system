/* Chapter 3 project — report: text without snprintf (Chapter 10, §10.1.3). */
#ifndef REPORT_H
#define REPORT_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "history.h"

#ifdef __cplusplus
extern "C" {
#endif

/* A bounded text buffer: every add checks the capacity, and the text always ends with '\0'. */
typedef struct { char *buf; size_t cap, len; bool cut; } text_t;

void   text_start(text_t *t, char *buf, size_t cap);
void   text_add(text_t *t, const char *s);
void   text_u32(text_t *t, uint32_t v);
void   text_dC(text_t *t, int16_t t_dC);              /* -123 -> "-12.3" */
size_t dC_to_text(char *buf, size_t cap, int16_t t_dC);

/* Build the report, one line at a time; out() prints one line. */
void report_print(const history_t *h, uint32_t out_of_range_s, void (*out)(const char *line));

#ifdef __cplusplus
}
#endif
#endif
