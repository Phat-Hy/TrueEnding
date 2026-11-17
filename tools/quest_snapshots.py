"""quest_snapshots.py - read the quest state out of TLS_MEM_DUMP_BIN windows.

WHY THIS EXISTS (2026-11-17, thirteenth session): the quest system is the only reward signal a
walk has (dossier 5z 27ak/27al), and TLS_DUMP_AT_PC cannot read a long run - it stops at <max>
hits and quest_checkCondition fires 5x/frame.  TLS_MEM_DUMP_BIN gives 4 ranges x 8 guest frames in
ONE run by absolute address, so a memdump of the managers is a TIME SERIES of the objective set.

For each frame it prints, per quest manager (found by its quest id at +0x14, NOT assumed):
    objective at +0x648, objective kind at +0x2DC, and the manager's +0xC0 target position
    (x at +0xC4, y at +0xD4, z at +0xE4 - the layout 5z 27an measured), plus that objective's own
    translation (+0x24, +0x34, +0x44) when the pointer is inside a dumped window.

A CHANGED +0x648 POINTER MEANS THAT QUEST'S OBJECTIVE COMPLETED.  Guest memory is BIG-ENDIAN.

Usage:
    python tools/quest_snapshots.py [--dir build/recomp] [--id 0A3E=2622 ...]
"""
import argparse
import glob
import os
import re
import struct

# quest id -> name, from 5z 27ak.  A manager is located by scanning each window for these ids at
# candidate 4-byte offsets whose position matches the manager's known layout (+0x14), which keeps
# this working if the heap moves.
KNOWN_IDS = {0x0A3E: 2622, 0x0A3F: 2623, 0x0A40: 2624, 0x0A1D: 2589, 0x0A1E: 2590}


def fl(d, o):
    return struct.unpack('>f', d[o:o + 4])[0]


def u32(d, o):
    return struct.unpack('>I', d[o:o + 4])[0]


def windows(rdir):
    out = {}
    for path in glob.glob(os.path.join(rdir, 'memdump_f*.bin')):
        m = re.search(r'memdump_f(\d+)_([0-9A-Fa-f]+)_([0-9A-Fa-f]+)\.bin$', path)
        if not m:
            continue
        frame, base = int(m.group(1)), int(m.group(2), 16)
        out.setdefault(base, {})[frame] = open(path, 'rb').read()
    return out


def find_managers(wins):
    """(base, frame, offset, quest id) for every known quest id seen in a window, once per manager."""
    hits = []
    for base, frames in wins.items():
        f0 = sorted(frames)[0]
        d = frames[f0]
        for off in range(0, len(d) - 4, 4):
            val = u32(d, off)
            if val in KNOWN_IDS:
                hits.append((base, off, KNOWN_IDS[val], val))
    return hits


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dir', default='build/recomp')
    args = ap.parse_args()

    wins = windows(args.dir)
    if not wins:
        print('no memdump windows in %s' % args.dir)
        return 1

    hits = find_managers(wins)
    # Keep offsets that look like a manager header: +0x14 == quest id and +0x00 a data pointer.
    managers = []
    seen = set()
    for base, off, qid, val in hits:
        if off < 0x14:
            continue
        off -= 0x14          # the hit is the quest id field; the manager starts 0x14 earlier
        key = (base, off)
        if key in seen:
            continue
        seen.add(key)
        frames = wins[base]
        f0 = sorted(frames)[0]
        d = frames[f0]
        if off + 0x660 > len(d):
            continue
        vt = u32(d, off)
        managers.append((base, off, qid, vt))

    if not managers:
        print('no quest manager headers found (looked for +0x14 in %s)' % list(KNOWN_IDS.values()))
        return 2

    for base, off, qid, vt in sorted(managers, key=lambda m: m[2]):
        frames = sorted(wins[base])
        print('\nquest %d  manager 0x%08X (window +0x%05X, vtable 0x%08X)'
              % (qid, base + off, off, vt))
        prev = None
        for f in frames:
            d = wins[base][f]
            if off + 0x660 > len(d):
                continue
            obj = u32(d, off + 0x648)
            kind = u32(d, off + 0x2DC)
            tx, ty, tz = fl(d, off + 0xC4), fl(d, off + 0xD4), fl(d, off + 0xE4)
            otxt = ''
            if obj:
                for b2, fr2 in wins.items():
                    if b2 <= obj < b2 + len(fr2[f]) and obj - b2 + 0x50 <= len(fr2[f]):
                        o2 = obj - b2
                        otxt = ' obj+0x18 t=(%.2f,%.2f,%.2f)' % (
                            fl(fr2[f], o2 + 0x24), fl(fr2[f], o2 + 0x34), fl(fr2[f], o2 + 0x44))
                        break
            changed = ''
            if prev is not None:
                if obj != prev[0]:
                    changed += ' <== OBJECTIVE POINTER CHANGED'
                if kind != prev[1]:
                    changed += ' <== KIND CHANGED'
            prev = (obj, kind)
            print('  f=%-6d objective=0x%08X kind=%-4d target=(%8.2f,%7.2f,%9.2f)%s%s'
                  % (f, obj, kind, tx, ty, tz, otxt, changed))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
