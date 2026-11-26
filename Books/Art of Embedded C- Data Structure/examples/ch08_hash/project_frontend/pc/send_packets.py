#!/usr/bin/env python3
"""Chapter 8 project — plays the radio module: sends binary node packets to the gateway board.

    pip install pyserial
    python3 send_packets.py /dev/ttyUSB0            (the USB-to-serial adapter; COM5 on Windows)
    python3 send_packets.py --check                  (no board: only the CRC check value)

16 nodes join, then 10 000 data packets: 1 % damaged, 5 % from nodes of another gateway, 3 % repeats.
At the end it prints what it sent; type STAT? on the Serial Monitor of the board and compare.
"""
import random, struct, sys, time

def crc16_ccitt(data: bytes) -> int:                  # CRC-16/CCITT-FALSE: poly 0x1021, init 0xFFFF (§8.1.3)
    crc = 0xFFFF
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    return crc

def packet(ptype: str, node_id: int, seq: int, payload: bytes = b"") -> bytes:
    body = struct.pack("<BIHB", ord(ptype), node_id, seq, len(payload)) + payload
    return body + struct.pack(">H", crc16_ccitt(body))          # the CRC: high byte first

def data_payload(mean: int) -> bytes:
    return struct.pack("<HHHB", mean, mean - 3, mean + 4, 1)    # mean, min, max, tips

BATCH = 0x2F31A000

def main() -> None:
    assert crc16_ccitt(b"123456789") == 0x29B1                  # the check value of this CRC
    if "--check" in sys.argv:
        print("CRC check value 0x29B1: ok"); return
    import serial                                               # pyserial
    port = serial.Serial(sys.argv[1], 115200)
    def send(p: bytes) -> None:
        port.write(p); port.flush(); time.sleep(0.005)          # a pause of 5 ms: the next packet starts clean
    for i in range(16):
        send(packet("J", BATCH + 16 * i, 0))
    rnd = random.Random(7); seq = [0] * 16; sent = dict(ok=0, damaged=0, other=0, repeat=0)
    for _ in range(10000):
        r, i = rnd.randrange(100), rnd.randrange(16)
        if r < 5:
            p = packet("D", 0x7A000000 + rnd.randrange(1000), 1, data_payload(1800)); sent["other"] += 1
        elif r < 8 and seq[i] > 0:
            p = packet("D", BATCH + 16 * i, seq[i], data_payload(1800)); sent["repeat"] += 1
        else:
            seq[i] = (seq[i] + 1) & 0xFFFF
            p = bytearray(packet("D", BATCH + 16 * i, seq[i], data_payload(1700 + r)))
            if r == 99:                                         # 1 %: flip one bit
                p[rnd.randrange(len(p))] ^= 1 << rnd.randrange(8)
                seq[i] -= 1; sent["damaged"] += 1
            else:
                sent["ok"] += 1
            p = bytes(p)
        send(p)
    print("sent:", sent, "- now type STAT? on the Serial Monitor")

if __name__ == "__main__":
    main()
