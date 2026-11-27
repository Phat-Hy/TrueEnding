"""logs_ap/_track_scan.py - WHICH MODEL ROOT TRACKS THE PLAYER? (2026-11-27, 5z 27cn 48)

One frame cannot tell the player's model from an NPC standing next to him (§27cn 48 found four matrices
within 6 u and 266 within 25 u).  What separates them is MOTION: the player's model root moves exactly as
the `[Nav]` position does, frame after frame, and an NPC's does not.

This reads a multi-frame `TLS_DUMP_AT_PC` run: the `[DumpAtPc]` lines give (hit, frame, r3, r4, lr), the
files give the 3x4 matrices (BIG-endian - guest memory is PowerPC), and for every address seen at >= 3
distinct frames it compares the translation's frame-to-frame delta with the player's own delta over the
same frames.  The best tracker is the player's model root; its heading is printed next to `hd`, `yaw` and
`fc` for the same frames.

Usage: python logs_ap/_track_scan.py logs_ap/nav_face4.log
"""
import collections
import math
import os
import re
import struct
import sys

DUMP = re.compile(r"\[DumpAtPc\] pc=0x([0-9A-F]+) frame=(-?\d+) r3=0x([0-9A-F]+) r4=0x([0-9A-F]+) "
                  r".*?lr=0x([0-9A-F]+)")
NAV = re.compile(r"\[Nav\] f(\d+) p=\(([-\d.]+),[-\d.]+,([-\d.]+)\).*?yaw=([-\d.]+).*?hd=([-\d.]+)"
                 r".*?fc=([-\d.]+)")
FILE = re.compile(r"atpc_[0-9A-F]+_(\d+)_([0-9A-F]{8})\.bin$")

log = sys.argv[1] if len(sys.argv) > 1 else "logs_ap/nav_face4.log"

nav = {}
for line in open(log, errors="replace"):
    m = NAV.search(line)
    if m:
        nav[int(m.group(1))] = (float(m.group(2)), float(m.group(3)),
                                float(m.group(4)), float(m.group(5)), float(m.group(6)))

hits = {}
for line in open(log, errors="replace"):
    m = DUMP.search(line)
    if m:
        hits[int(m.group(1))] = (int(m.group(2)), m.group(3), int(m.group(4), 16), int(m.group(5), 16))

# address -> list of (frame, translation, heading, r4, lr)
by_addr = collections.defaultdict(list)
for path in sorted(os.listdir("build/recomp")):
    m = FILE.search(path)
    if not m:
        continue
    n, addr = int(m.group(1)), m.group(2)
    blob = open(os.path.join("build/recomp", path), "rb").read()
    if len(blob) < 48 or n not in hits:
        continue
    frame, _r3, r4, lr = hits[n]
    v = struct.unpack(">12f", blob[:48])
    lens = [math.sqrt(sum(v[4 * r + c] ** 2 for c in range(3))) for r in range(3)]
    if not all(0.4 < x < 2.5 for x in lens):
        continue
    tx, ty, tz = v[3], v[7], v[11]
    if abs(tx) > 5000 or abs(tz) > 5000:
        continue
    h = math.degrees(math.atan2(v[2], v[10])) % 360.0   # the model's +Z, same convention as hd
    by_addr[addr].append((frame, (tx, ty, tz), h, r4, lr))

print("addresses with matrices: %d   nav rows: %d" % (len(by_addr), len(nav)))

scored = []
for addr, samples in by_addr.items():
    frames = sorted(set(s[0] for s in samples))
    if len(frames) < 3:
        continue
    errs, n = 0.0, 0
    for a, b in zip(frames, frames[1:]):
        pa, pb = nav.get(a), nav.get(b)
        if not pa or not pb:
            continue
        ta = next(s[1] for s in samples if s[0] == a)
        tb = next(s[1] for s in samples if s[0] == b)
        ex = (tb[0] - ta[0]) - (pb[0] - pa[0])
        ez = (tb[2] - ta[2]) - (pb[1] - pa[1])
        errs += math.hypot(ex, ez)
        n += 1
    if n:
        scored.append((errs / n, addr, frames, samples))

scored.sort()
print("\n%-10s %5s %8s  %-22s %8s %8s %8s %8s" % ("addr", "frm", "meanErr", "translation", "h(model)", "hd", "yaw", "fc"))
for err, addr, frames, samples in scored[:10]:
    f0 = frames[0]
    s = next(x for x in samples if x[0] == f0)
    nv = nav.get(f0)
    print("0x%-8s %5d %8.2f  (%7.1f,%6.1f,%8.1f) %8.1f %8.1f %8.1f %8.1f" % (
        addr, len(frames), err, s[1][0], s[1][1], s[1][2], s[2],
        nv[3] if nv else float("nan"), nv[2] if nv else float("nan"), nv[4] if nv else float("nan")))

if scored and scored[0][0] < 1.0:
    err, addr, frames, samples = scored[0]
    print("\n=> 0x%s TRACKS the player (mean delta error %.2f u over %d frames)." % (addr, err, len(frames)))
    print("   its heading vs the row's own columns, frame by frame:")
    for f in frames:
        s = next(x for x in samples if x[0] == f)
        nv = nav.get(f)
        if not nv:
            continue
        print("   f%-6d model h %7.1f | hd %7.1f | yaw %7.1f | fc %7.1f | r4=%d lr=0x%08X" % (
            f, s[2], nv[3], nv[2], nv[4], s[3], s[4]))
else:
    print("\n=> no address tracks the player across these frames.")
