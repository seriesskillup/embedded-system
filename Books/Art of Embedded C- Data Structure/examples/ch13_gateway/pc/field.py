#!/usr/bin/env python3
"""Chapter 13 — plays the radio module, the 16 soil nodes of a 4 x 4 field and their mesh reports, for the joined
gateway (Figure 13.6). Everything goes to Serial1 of the board through a USB-to-serial adapter at 115 200 baud.

    pip install pyserial
    python3 field.py /dev/ttyUSB0                  (the adapter; COM5 on Windows)
    python3 field.py /dev/ttyUSB0 --cut 60         (after 60 s, a barrier between columns 1 and 2: CUT 2 3 6 7 ...)
    python3 field.py /dev/ttyUSB0 --silent 3       (node 3 stops sending after the first minute)
    python3 field.py /dev/ttyUSB0 --dry            (the moisture falls slowly: the irrigation alarm comes)
    python3 field.py --check                       (no board: the CRC check value and one packet of each type)

Bench time: one second stands for one minute. The 16 nodes join in ID order, so that node number i is the node at
grid position i (the mesh reports use node numbers as vertices, Chapter 12). Each node sends a data packet every 5 s,
and every node and the gateway's own radio module send a mesh report ('N', Chapter 13) every 2 s: the gateway
rebuilds the mesh once a (bench) minute and drops reports older than 3 minutes. Watch the board's Serial Monitor.
"""
import random, struct, sys, time

def crc16_ccitt(data: bytes) -> int:                  # CRC-16/CCITT-FALSE: poly 0x1021, init 0xFFFF (Chapter 8)
    crc = 0xFFFF
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    return crc

def packet(ptype: str, node_id: int, seq: int, payload: bytes = b"") -> bytes:
    body = struct.pack("<BIHB", ord(ptype), node_id, seq, len(payload)) + payload
    return body + struct.pack(">H", crc16_ccitt(body))

def data_payload(mean: int) -> bytes:
    mean = max(3, min(4091, mean))
    return struct.pack("<HHHB", mean, mean - 3, mean + 4, 0)

BATCH = 0x2F31A000                                    # the IDs of one production batch: BATCH + 16 * i
GW_ID = 0xFFFFFFFF                                    # the gateway's own radio module in an 'N' packet: vertex 16

def field(cut: bool):                                 # the sample field of Chapter 12 (Figure 12.2)
    heard = [0] * 17; fair = [0] * 17; poor = [0] * 17
    for a in range(16):
        for b in range(16):
            if a == b or (cut and (a % 4 < 2) != (b % 4 < 2)):
                continue
            dx, dy = abs(a % 4 - b % 4), abs(a // 4 - b // 4)
            if dx + dy == 1: heard[a] |= 1 << b
            elif dx == 1 and dy == 1: heard[a] |= 1 << b; fair[a] |= 1 << b
            elif (dx, dy) in ((2, 0), (0, 2)): heard[a] |= 1 << b; poor[a] |= 1 << b
    heard[16] = 1 << 0 | 1 << 4 | 1 << 1; fair[16] = 1 << 4; poor[16] = 1 << 1
    heard[0] |= 1 << 16; heard[4] |= 1 << 16; fair[4] |= 1 << 16; heard[1] |= 1 << 16; poor[1] |= 1 << 16
    return heard, fair, poor

def nbr_packet(v: int, h: int, f: int, p: int) -> bytes:
    return packet("N", GW_ID if v == 16 else BATCH + 16 * v, 0, struct.pack("<III", h, f, p))

def main() -> None:
    assert crc16_ccitt(b"123456789") == 0x29B1
    if "--check" in sys.argv:
        print("CRC check value 0x29B1: ok")
        print("D:", packet("D", BATCH, 1, data_payload(1700)).hex(" "))
        h, f, p = field(False)
        print("N:", nbr_packet(16, h[16], f[16], p[16]).hex(" "))
        return
    import serial                                     # pyserial
    port = serial.Serial(sys.argv[1], 115200)
    arg = lambda name, d: float(sys.argv[sys.argv.index(name) + 1]) if name in sys.argv else d
    silent, cut_at, dry = int(arg("--silent", -1)), arg("--cut", -1), "--dry" in sys.argv
    def send(pk: bytes) -> None:
        port.write(pk); port.flush(); time.sleep(0.005)          # a pause of 5 ms: the next packet starts clean
    for i in range(16):
        send(packet("J", BATCH + 16 * i, 0))
    rnd = random.Random(9)
    moist = [1500 + rnd.randrange(800) for _ in range(16)]
    seq = [0] * 16
    t0 = time.time(); next_data = next_nbr = t0; i = 0; sent = 0
    print("16 joins sent; data every 5 s per node, mesh reports every 2 s. Ctrl+C to stop.")
    try:
        while True:
            now = time.time()
            if now >= next_nbr:
                h, f, p = field(cut_at >= 0 and now - t0 > cut_at)
                for v in range(17):
                    if v != silent or now - t0 < 60:
                        send(nbr_packet(v, h[v], f[v], p[v]))
                next_nbr += 2.0
            if now >= next_data:
                if i != silent or now - t0 < 60:
                    moist[i] += rnd.randrange(-30, 31) - (25 if dry else 0)
                    seq[i] = (seq[i] + 1) & 0xFFFF
                    send(packet("D", BATCH + 16 * i, seq[i], data_payload(moist[i]))); sent += 1
                i = (i + 1) % 16
                next_data += 5.0 / 16
            time.sleep(0.01)
            print(f"{now - t0:7.0f} s: {sent} data packets", end="\r")
    except KeyboardInterrupt:
        print(f"\nstopped after {sent} data packets")

if __name__ == "__main__":
    main()
