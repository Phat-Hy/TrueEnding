"""scen_entries.py - decode a map's SCENARIO SEQUENCE ENTRY table out of a guest memdump.

WHY THIS EXISTS (2026-11-18, fifteenth session): the field's story is driven by the sequence list in
the map's scenario data (`fn_80399148`): it walks `count = *(scenarioData+0xE4)` entries of 0x48 bytes
at `*(scenarioData+0xE8)` and runs each entry's SCRIPT only when the entry is "ready".  Readiness is
`fn_803ACE18(state, index, out, 1)`, which either
  * recurses into sub-conditions (`state+0x148 + entry[+0x2C]*12`, a {count, ?, index-array} record), or
  * for a leaf entry, builds a transform from the entry's own floats and calls `fn_80051CD8` - i.e. a
    GEOMETRIC TRIGGER REGION: the entry carries a position at `+0x04/+0x08/+0x0C`, a scalar at `+0x14`
    (radius/rotation) and a second position at `+0x18/+0x1C/+0x20`.
So the entry table is the map's list of "where the story happens".  This tool prints it, and can sort
entries by distance to a point so a navigation leg can aim at a real trigger instead of a quest marker.

The script a ready entry runs is found through `state+0x100 + idx*12` (a "script slot" record) and the
tree at `state+0x80`; `entry[+0x2C]` is the slot index (or -1 = use the entry index).

Usage:
    python tools/scen_entries.py --dump build/recomp/memdump_f6000_81642F90_2800.bin --base 0x81642F90
    ... --count 140 --near 22.81,-368.17        # sort by distance to a world point (x,z)
    ... --ranged                                   # only entries whose floats look like map positions
"""
import argparse
import os
import struct
import sys

STRIDE = 0x48


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dump', required=True)
    ap.add_argument('--base', default='0x81642F90')
    ap.add_argument('--count', type=int, default=140)
    ap.add_argument('--near', default='')
    ap.add_argument('--ranged', action='store_true')
    args = ap.parse_args()

    base = int(args.base, 0)
    data = open(args.dump, 'rb').read()
    n = min(args.count, len(data) // STRIDE)
    print('entries dump %s: %d bytes -> %d entries of 0x%X at 0x%08X' %
          (os.path.basename(args.dump), len(data), n, STRIDE, base))

    def u(off):
        return struct.unpack('>I', data[off:off + 4])[0]

    def f(off):
        return struct.unpack('>f', data[off:off + 4])[0]

    def inmap(v):
        return -4000.0 < v < 4000.0

    rows = []
    for i in range(n):
        o = i * STRIDE
        eid = u(o + 0)
        fl = [f(o + 4 + 4 * k) for k in range(9)]
        ptr = u(o + 0x28)
        slot = u(o + 0x2C)
        rows.append((i, eid, fl, ptr, slot))

    near = None
    if args.near:
        nx, nz = [float(v) for v in args.near.split(',')]
        near = (nx, nz)
        rows.sort(key=lambda r: (r[2][0] - nx) ** 2 + (r[2][2] - nz) ** 2)

    print('%4s %10s  %-46s %10s %6s %s' % ('idx', 'id', 'floats +04,+08,+0C,+10,+14,+18,+1C,+20,+24', 'ptr+28', 'slot', 'dist'))
    for i, eid, fl, ptr, slot in rows:
        geo = all(inmap(v) for v in (fl[0], fl[2], fl[5], fl[7]))
        if args.ranged and not geo:
            continue
        d = ''
        if near:
            import math
            d = '%.1f' % math.hypot(fl[0] - near[0], fl[2] - near[1])
        fs = ' '.join('%8.2f' % v for v in fl)
        print('%4d %10d  %s %08X %6d %s%s' % (i, eid, fs, ptr, slot, d, '' if geo else ' (non-map floats)'))
    return 0


if __name__ == '__main__':
    sys.exit(main())
