/* Chapter 12 project — the gateway's mesh table (§12.6).
 * Each node reports the vertices it hears, with a rating of each link; the gateway reports its own. Once per period
 * the gateway rebuilds: links that both ends confirm (§12.2), hops and the route of every node (§12.1.3), the groups
 * (§12.3), and the broadcast tree of least cost (§12.4). A node that leaves the gateway's group, or comes back, is
 * reported at once (CUT / JOINED). The console shows which nodes the irrigation alarm is based on, and their routes.
 * On the bench the reports are console lines (`nbr ...`); in Chapter 13 the front end's 'N' packets call
 * mesh_gw_report() directly, and the gateway's timer calls mesh_gw_rebuild() once per period. No RTOS, no malloc, no recursion. */
#ifndef MESH_H
#define MESH_H
#include <stdbool.h>
#include <stdint.h>
#include "io.h"
#include "graphs.h"
#ifdef __cplusplus
extern "C" {
#endif

#define MESH_AGE_PERIODS 3u                 /* a report older than 3 periods is dropped */
#define MESH_LINE_MAX    48u

typedef struct {
    const io_t *io;
    uint32_t period_ms, next_ms;
    mesh_t   m;                             /* the reports and the confirmed links */
    uint32_t at[MESH_N];                    /* the time of each vertex's report */
    uint32_t has;                           /* the vertices with a report */
    uint32_t alarm;                         /* the nodes the irrigation alarm is based on (Chapter 11) */
    /* the result of the last rebuild */
    uint8_t  hops[MESH_N], via[MESH_N];     /* breadth first from the gateway: hops and the next vertex toward it */
    uint8_t  tree[MESH_N];                  /* the broadcast tree of least cost: the parent of each vertex */
    uf_t     uf;                            /* the groups */
    uint32_t reached;                       /* the gateway's group */
    uint16_t tree_cost;
    uint8_t  oneway;
    uint32_t rebuilds;
    char     line[MESH_LINE_MAX]; uint8_t len;
} meshgw_t;

void mesh_gw_init(meshgw_t *g, const io_t *io, uint32_t period_ms);
void mesh_gw_report(meshgw_t *g, uint8_t v, uint32_t heard, uint32_t fair, uint32_t poor);   /* one 'N' report */
void mesh_gw_rebuild(meshgw_t *g);          /* links, hops, groups, tree; CUT and JOINED lines */
void mesh_gw_command(meshgw_t *g, const char *line);   /* Chapter 13: one console command (the words after `mesh`) */
#ifdef __cplusplus
}
#endif
#endif
