# Chapter 12 project — the gateway's mesh table (reference solution)

The reference solution of §12.8.3. Each vertex (16 nodes and the gateway) reports the vertices it hears, with a
rating of each link. Once per period the gateway rebuilds: the links that both ends confirm (§12.2), the hops and the
route of every node (§12.1.2), the groups (§12.3) and the broadcast tree of least cost (§12.4). A node that leaves
the gateway's group, or comes back, is reported at once with a `CUT` or `JOINED` line. The console shows the mesh,
the groups, the tree, the route of a node, and which nodes the irrigation alarm is based on (`why`).
No RTOS, no `malloc`, no recursion. In the final build (Lab Manual) the reports come from the front end's `'N'` packets.

| Folder / file | Context | What it is |
|---|---|---|
| `gateway/gateway.ino` | target (XIAO SAMD21) | the sketch: `mesh_gw_poll` in the main loop |
| `gateway/src/mesh.c`, `mesh.h` | host and target | the mesh table, the rebuild, the console |
| `gateway/src/graphs.*` | copies | from `examples/ch12_graphs` (`examples/tools/sync_lab_src.py`) |
| `gateway/src/io.h`, `io_xiao.cpp` | port / target only | `millis()`, `Serial` (USB) |
| `host/harness.c`, `io_fake.*` | host only | the tests: one per item of "What can go wrong" (§12.8.3); the sample field of `../contrast.c` |
| `pc/field.py` | PC | plays the 16 nodes of a 4 x 4 field and the gateway's radio (needs pyserial); `--cut`, `--silent`, `--alarm` |

## Build and run the host harness

```sh
cd examples/ch12_graphs/project_mesh/host
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src -I../.. harness.c io_fake.c \
    ../gateway/src/mesh.c ../gateway/src/graphs.c ../../contrast.c ../../hashcrc.c ../../crc16_table.c -o h && ./h
```

It prints:

```
mesh table harness: 15 of 15 checks passed
sizeof(meshgw_t) = 520 bytes: reports and links 272, results 90, the rest 158
```

(The sizes are those of a 64-bit PC; on the SAMD21, `meshgw_t` is 512 bytes.)

## On the bench

No wiring. Upload `gateway/gateway.ino`, close the Serial Monitor, run `python3 pc/field.py <port> --cut 60 --alarm 0C01`.
It prints what the gateway answers; type the commands into a second terminal, or add them to the script.

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Item | Value |
|---|---|
| RAM: `meshgw_t` | 512 bytes: reports and links 272, the results of the last rebuild 90, the times of the reports 68, the console line and the rest |
| Flash | `mesh.c` 2.7 KB, `graphs.c` 1.1 KB |
| Stack | `mesh_gw_rebuild` 560 bytes (Kruskal's list of 136 links, 408 bytes, lives only during the rebuild) + `mesh_mst` 184 |

*Status: the host harness passes with the sanitizers; `mesh.c`, `graphs.c` and the sketch compile with
`arm-none-eabi-gcc`/`g++` 13.2 for the Cortex-M0+ (the sketch against a stub of the Arduino API). Not yet run on a board.*
