"""motion_scan.py - find a MOVING world position in a guest-memory motion scan.

WHY THIS EXISTS (2026-11-17, thirteenth session): phase 6 needs the player's own coordinates to
steer a walk, and six routes to them have failed (quest managers' +0xF0 is a (1,1,1,1) scale, not a
position; quest_evaluateMilestoneData is never dispatched; ...).  Rather than guess one more
function's register, this finds the position by MOTION: TLS_MEM_DUMP_BIN writes a window of guest
memory at several guest frames (one run, up to 4 windows x 8 frames), the character walks between
them, and the player transform is the one float triple in that window that moves like a walking
character.

It also VALIDATES the dump before believing anything: a caller-supplied anchor (absolute guest
address -> expected u32) proves the window really is the object it is supposed to be.  Heap
addresses are stable across runs of one boot schedule, but only a check can say so.

Usage:
    python tools/motion_scan.py --anchor 816B59C0:0A3E [--anchor ...] [--dir build/recomp]

The dump files are `memdump_f<frame>_<addr>_<len>.bin`, written by recomp/host_runner.c
(host_dump_mem_bin).  Output: one line per candidate, ordered by path smoothness.
"""
import argparse
import glob
import math
import os
import re
import struct
import sys

current_base = 0           # guest address of the window being scanned (set in main)
PLAUSIBLE_ABS = 2000.0      # a coordinate component bigger than this is not a map position
GROUND_BAND = 400.0         # map y range we expect (markers span 4.6 .. 41.6)


def load(files):
    """{frame: bytes} for the dump files of one window."""
    out = {}
    for path in files:
        m = re.search(r'memdump_f(\d+)_([0-9A-Fa-f]+)_([0-9A-Fa-f]+)\.bin$', path)
        if not m:
            continue
        out[int(m.group(1))] = (int(m.group(2), 16), int(m.group(3), 16), open(path, 'rb').read())
    return out


def verify(blobs, anchors):
    """Check every anchor that falls INSIDE this window.  An anchor in another window is not a
    failure - the windows are disjoint slices of the heap, and one anchor per window is what proves
    that window is the object it claims to be.  Returns (checked, ok)."""
    checked = 0
    ok = True
    for addr, want, name in anchors:
        for frame, (base, length, data) in blobs.items():
            if base <= addr < base + len(data):
                off = addr - base
                if off + 4 > len(data):
                    break
                got = struct.unpack('>I', data[off:off + 4])[0]
                checked += 1
                if got != want:
                    print('ANCHOR FAIL %s 0x%08X = 0x%08X, expected 0x%08X (frame %d)'
                          % (name, addr, got, want, frame))
                    ok = False
                else:
                    print('ANCHOR OK   %s 0x%08X = 0x%08X' % (name, addr, want))
                break
    return checked, ok


def fl(data, off):
    return struct.unpack('>f', data[off:off + 4])[0]


def candidates(frames, max_off, stride):
    """Yield (offset, [(frame, x, y, z)...]) for every offset whose float triple is plausible."""
    for off in range(0, max_off, stride):
        vec = []
        for f in frames:
            base, _, data = blobs_global[f]
            if off + 12 > len(data):
                vec = None
                break
            x, y, z = fl(data, off), fl(data, off + 4), fl(data, off + 8)
            if not (math.isfinite(x) and math.isfinite(y) and math.isfinite(z)):
                vec = None
                break
            if max(abs(x), abs(y), abs(z)) > PLAUSIBLE_ABS or abs(y) > GROUND_BAND:
                vec = None
                break
            vec.append((f, x, y, z))
        if vec:
            yield off, vec


def score(vec):
    """Smoothness of the path: penalise steps that are huge or wildly uneven, reward total motion."""
    xs = [v[1] for v in vec]
    zs = [v[3] for v in vec]
    if max(xs) - min(xs) < 0.5 and max(zs) - min(zs) < 0.5:
        return None                      # static: not a walking character
    steps = []
    for a, b in zip(vec, vec[1:]):
        steps.append(math.dist((a[1], a[2], a[3]), (b[1], b[2], b[3])))
    if any(s > 900.0 for s in steps):
        return None                      # teleport
    total = sum(steps)
    mean = total / len(steps)
    var = sum((s - mean) ** 2 for s in steps) / len(steps)
    cv = math.sqrt(var) / mean if mean > 0 else 1e9
    return (cv, total, mean)


def matrix_scan(frames, length, top):
    """Find 3x4 affine matrices whose 3x3 block is orthonormal (a world transform) and whose
    translation moves.  Two layouts are tried because both are in use in this engine:
      'row'  - rows 0x10 apart, 4 floats each (translation in the 4th column of each row)
      'col'  - the objective+0x18 layout: element (r,c) at o + r*4 + c*0x10 (translation = col 1)
    The camera and every character model carry one of these, so a hit is a candidate for either.
    """
    hits = []
    for o in range(0, length - 0x40, 4):
        for layout in ('row', 'col', 'row4'):
            if layout == 'row':
                m = [[fl(blobs_global[frames[0]][2], o + r * 0x10 + c * 4) for c in range(4)]
                     for r in range(3)]
            elif layout == 'row4':
                # full 4x4 homogeneous with the translation in the LAST ROW (D3D row-vector)
                m = [[fl(blobs_global[frames[0]][2], o + r * 0x10 + c * 4) for c in range(4)]
                     for r in range(4)]
            else:
                m = [[fl(blobs_global[frames[0]][2], o + r * 4 + c * 0x10) for c in range(3)]
                     for r in range(3)]
            if layout in ('row', 'row4'):
                rot = [[m[r][c] for c in range(3)] for r in range(3)]
            else:
                rot = [row[:] for row in m]
            # orthonormality of the 3x3 block
            def dot(a, b):
                return sum(x * y for x, y in zip(a, b))
            ok = True
            for r in range(3):
                n = math.sqrt(dot(rot[r], rot[r]))
                if not (0.90 < n < 1.10):
                    ok = False
                    break
            if not ok:
                continue
            for a in range(3):
                for b in range(a + 1, 3):
                    if abs(dot(rot[a], rot[b])) > 0.08:
                        ok = False
            if not ok:
                continue
            # translation per frame
            vec = []
            for f in frames:
                d = blobs_global[f][2]
                if layout == 'row':
                    t = (fl(d, o + 0xC), fl(d, o + 0x1C), fl(d, o + 0x2C))
                elif layout == 'row4':
                    t = (fl(d, o + 0x30), fl(d, o + 0x34), fl(d, o + 0x38))
                else:
                    t = (fl(d, o + 4), fl(d, o + 0x14), fl(d, o + 0x24))
                if max(abs(v) for v in t) > PLAUSIBLE_ABS:
                    vec = None
                    break
                vec.append((f,) + t)
            if not vec:
                continue
            s = score(vec)
            if s is None:
                continue
            hits.append((s[0], s[1], o, layout, vec))
    hits.sort(key=lambda h: (h[0], -h[1]))
    seen = set()
    shown = 0
    for cv, total, o, layout, vec in hits:
        key = (layout, o)
        if key in seen:
            continue
        seen.add(key)
        path = '  '.join('(%.2f,%.2f,%.2f)' % (v[1], v[2], v[3]) for v in vec)
        print('  MATRIX cv=%.3f total=%7.2f %s 0x%08X(+0x%05X)  %s'
              % (cv, total, layout, current_base + o, o, path))
        shown += 1
        if shown >= top:
            break
    return hits


def main():
    global blobs_global
    ap = argparse.ArgumentParser()
    ap.add_argument('--dir', default='build/recomp')
    ap.add_argument('--anchor', action='append', default=[],
                    help='ADDR:EXPECTED_HEX[,NAME] - proves the window is the object it should be')
    ap.add_argument('--stride', type=int, default=4)
    ap.add_argument('--top', type=int, default=12)
    ap.add_argument('--minframes', type=int, default=8,
                    help='ignore windows with fewer dumps than this (stale files from older runs)')
    args = ap.parse_args()

    anchors = []
    for a in args.anchor:
        spec, _, name = a.partition(',')
        addr_s, want_s = spec.split(':')
        anchors.append((int(addr_s, 16), int(want_s, 16), name or addr_s))

    by_window = {}
    for path in glob.glob(os.path.join(args.dir, 'memdump_f*.bin')):
        m = re.search(r'memdump_f\d+_([0-9A-Fa-f]+)_([0-9A-Fa-f]+)\.bin$', path)
        if not m:
            continue
        by_window.setdefault(int(m.group(1), 16), []).append(path)

    if not by_window:
        print('no memdump_f*.bin in %s' % args.dir)
        return 1

    bad = 0
    for base in sorted(by_window):
        blobs = load(by_window[base])
        blobs_global = blobs
        global current_base
        current_base = base
        frames = sorted(blobs)
        length = min(len(b) for (_, _, b) in blobs.values())
        print('\n=== window 0x%08X  %d frames %s  %d bytes ===' % (base, len(frames), frames, length))
        if len(frames) < args.minframes:
            print('  skipped: %d frames < --minframes %d (a stale dump from an older run)'
                  % (len(frames), args.minframes))
            continue
        checked, ok = verify(blobs, anchors)
        if not ok:
            bad += 1
            print('  (an anchor mismatched in this window - its offsets are not trustworthy)')
            continue
        if anchors and checked == 0:
            print('  (no anchor of this dump falls in this window - offsets unverified)')

        rows = []
        off = 0
        for off, vec in candidates(frames, length - 12, args.stride):
            s = score(vec)
            if s is None:
                continue
            cv, total, mean = s
            rows.append((cv, total, mean, off, vec))
        rows.sort(key=lambda r: (r[0], -r[1]))
        for cv, total, mean, off, vec in rows[:args.top]:
            path = '  '.join('(%.2f,%.2f,%.2f)' % (v[1], v[2], v[3]) for v in vec)
            print('  cv=%.3f total=%7.2f meanstep=%6.2f  +0x%05X  %s'
                  % (cv, total, mean, off, path))
        if not rows:
            print('  no moving plausible triple in this window')
        matrix_scan(frames, length, args.top)
    return 0 if bad == 0 else 2


if __name__ == '__main__':
    sys.exit(main())
