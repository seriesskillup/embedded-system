#!/usr/bin/env python3
"""Chapter 12 project — plays the 16 soil nodes of a 4 x 4 field (30 m apart) and the gateway's own radio.
Once per period it sends one `nbr <vertex> <heard> <fair> <poor>` line per vertex to the gateway's USB console:
the links to the four nearest nodes are good, to a diagonal fair, two steps along a row or column poor.
  python3 field.py /dev/ttyACM0 [--period 10] [--cut 60] [--silent 5] [--alarm 0C01]
--cut S: after S seconds, a barrier between columns 1 and 2 (no link crosses it).
--silent N: node N stops reporting.   Needs pyserial."""
import argparse, time, serial

def field(cut):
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
    heard[10] &= ~(1 << 15); heard[15] |= 1 << 10; fair[15] |= 1 << 10      # one way only
    return heard, fair, poor

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("port"); ap.add_argument("--period", type=float, default=10)
    ap.add_argument("--cut", type=float, default=-1); ap.add_argument("--silent", type=int, default=-1)
    ap.add_argument("--alarm", default=None)
    a = ap.parse_args()
    s = serial.Serial(a.port, 115200, timeout=0.1); t0 = time.time()
    if a.alarm: s.write(("alarm %s\n" % a.alarm).encode())
    while True:
        cut = a.cut >= 0 and time.time() - t0 > a.cut
        h, f, p = field(cut)
        for v in range(17):
            if v == a.silent: continue
            s.write(("nbr %d %X %X %X\n" % (v, h[v], f[v], p[v])).encode()); time.sleep(0.02)
        end = time.time() + a.period
        while time.time() < end:
            line = s.readline().decode(errors="replace").strip()
            if line: print(line)

if __name__ == "__main__":
    main()
