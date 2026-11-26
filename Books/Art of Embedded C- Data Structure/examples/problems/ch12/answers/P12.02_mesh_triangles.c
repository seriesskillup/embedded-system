/* P12.02 — sample answer. Try the problem first! */
#include "../P12.02_mesh_triangles/problem.h"

static uint8_t pop(uint32_t x) { uint8_t c = 0; while (x) { x &= x - 1u; c++; } return c; }

uint32_t triangles(const uint32_t *row, uint8_t n)
{
    uint32_t t = 0;
    for (uint8_t a = 0; a < n; a++) {
        uint32_t up = (a == 31u) ? 0u : row[a] & ~((2u << a) - 1u);        /* the links a-b with b > a */
        while (up) {
            uint8_t b = 0; while (!((up >> b) & 1u)) b++;
            up &= up - 1u;
            uint32_t above = (b == 31u) ? 0u : ~((2u << b) - 1u);           /* the vertices c > b */
            t += pop(row[a] & row[b] & above);                              /* common neighbours: third vertices */
        }
    }
    return t;
}
