#!/usr/bin/env python3
"""Chapter 2 project — plays the radio module and 16 soil nodes for the gateway board (Figure 1.2 of the book).

    pip install pyserial
    python3 field.py /dev/ttyUSB0                   (the USB-to-serial adapter; COM5 on Windows)
    python3 field.py /dev/ttyUSB0 --silent 3        (node 3 stops sending after the first minute)
    python3 field.py /dev/ttyUSB0 --repeat 10 --late 5 --loss 3   (percent of the data packets)
    python3 field.py /dev/ttyUSB0 --restart 4       (node 4 restarts after one minute: its sequence starts at 0)
    python3 field.py /dev/ttyUSB0 --silent 3        (node 3 stops sending after the first minute)
    python3 field.py --check                        (no board: the CRC check value and one packet)

Bench time: one second stands for one minute. The 16 nodes join, then each one sends a data packet every
5 s (5 minutes in the field), with a moisture value (12-bit raw) that drifts slowly. The packets are those of
Chapter 8: type, ID, sequence number, length, payload (mean, min, max, tips), CRC-16 (high byte first).
Watch the Serial Monitor of the board: a PERIOD line every 5 s with the nodes heard and missing; type heard and stat.
At the end (Ctrl+C), the script prints what the board should count.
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

def main() -> None:
    assert crc16_ccitt(b"123456789") == 0x29B1
    if "--check" in sys.argv:
        print("CRC check value 0x29B1: ok; a data packet:", packet("D", BATCH, 1, data_payload(1700)).hex(" "))
        return
    import serial                                     # pyserial
    port = serial.Serial(sys.argv[1], 115200)
    silent = int(sys.argv[sys.argv.index("--silent") + 1]) if "--silent" in sys.argv else -1
    def opt(name, d=0): return int(sys.argv[sys.argv.index(name) + 1]) if name in sys.argv else d
    p_rep, p_late, p_loss, restart = opt("--repeat"), opt("--late"), opt("--loss"), opt("--restart", -1)
    cnt = {"sent": 0, "repeats": 0, "lost": 0}
    held = {}
    def send(p: bytes) -> None:
        port.write(p); port.flush(); time.sleep(0.005)          # a pause of 5 ms: the next packet starts clean
    rnd = random.Random(9)
    order = list(range(16)); rnd.shuffle(order)                 # not in ID order: the tree stays reasonable
    for i in order:
        send(packet("J", BATCH + 16 * i, 0))
    moist = [1500 + rnd.randrange(800) for _ in range(16)]
    seq = [0] * 16
    t0 = time.time(); sent = 0
    print("16 joins sent; data every 5 s per node. Ctrl+C to stop.")
    try:
        while True:
            for i in range(16):
                if i == silent and time.time() - t0 > 60:
                    continue
                moist[i] += rnd.randrange(-30, 31)
                if i == restart and 60 < time.time() - t0 < 66:
                    seq[i] = 0                                  # the node restarted: its counter starts again
                seq[i] = (seq[i] + 1) & 0xFFFF
                p = packet("D", BATCH + 16 * i, seq[i], data_payload(moist[i]))
                r = rnd.randrange(100)
                if r < p_loss:
                    cnt["lost"] += 1                            # lost on the air: never sent
                elif r < p_loss + p_late and i not in held:
                    held[i] = p                                 # sent after the node's next packet
                else:
                    send(p); sent += 1; cnt["sent"] += 1
                    if i in held: send(held.pop(i)); sent += 1; cnt["sent"] += 1
                    if rnd.randrange(100) < p_rep: send(p); cnt["repeats"] += 1
                time.sleep(5.0 / 16)                            # spread the 16 nodes over the 5 s
            print(f"{time.time() - t0:7.0f} s: {sent} data packets sent", end="\r")
    except KeyboardInterrupt:
        print(f"\nstopped after {sent} data packets: {cnt['sent']} different (new + late), {cnt['repeats']} repeats (dup), "
              f"{cnt['lost']} lost on the air (lost + holes), {len(held)} still held back")

if __name__ == "__main__":
    main()
