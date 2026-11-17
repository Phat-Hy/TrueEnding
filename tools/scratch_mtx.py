"""scratch_mtx.py - read the model-root scratch matrix that `atn_Model_loadNodeMatrices` fills.

WHY THIS EXISTS (2026-11-17, thirteenth session): `GXLoadPosMtxImm` (0x80618350) is called from
exactly one function - `atn_Model_loadNodeMatrices` (0x8009B9E8) - and the model's ROOT world matrix
is copied into a FIXED static scratch buffer (`0x808B7920`) before the load, while the rotation-only
copy goes to `0x80898FD0`.  So `TLS_MEM_DUMP_BIN=0x808B7920,0x40,<frames>` samples whichever model
root was loaded last at each frame boundary, with no probe and no rebuild.

This prints, per sampled guest frame, the 3x4 matrix, its translation and its orthonormality.  A
translation that MOVES across frames is a moving object's world position; a static one is a level
chunk.  Guest memory is BIG-ENDIAN.

Usage:
    python tools/scratch_mtx.py [--addr 808B7920] [--dir build/recomp]
"""
import argparse
import glob
import os
import re
import struct


def f(d, o):
    return struct.unpack('>f', d[o:o + 4])[0]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--addr', default='808B7920')
    ap.add_argument('--dir', default='build/recomp')
    args = ap.parse_args()
    addr = int(args.addr, 16)

    rows = {}
    for path in glob.glob(os.path.join(args.dir, 'memdump_f*_%08X_*.bin' % addr)):
        m = re.search(r'memdump_f(\d+)_([0-9A-Fa-f]+)_([0-9A-Fa-f]+)\.bin$', path)
        if not m:
            continue
        rows[int(m.group(1))] = open(path, 'rb').read()

    if not rows:
        print('no dumps of 0x%08X in %s' % (addr, args.dir))
        return 1

    print('scratch 0x%08X - %d frames' % (addr, len(rows)))
    prev = None
    for fr in sorted(rows):
        d = rows[fr]
        if len(d) < 48:
            print('  f=%-6d short dump (%d bytes)' % (fr, len(d)))
            continue
        m = [[f(d, r * 16 + c * 4) for c in range(4)] for r in range(3)]
        rot = [m[r][:3] for r in range(3)]
        norms = [sum(v * v for v in r) ** 0.5 for r in rot]
        t = [m[r][3] for r in range(3)]
        step = ''
        if prev is not None:
            step = ' d=(%7.2f %7.2f %7.2f)' % (t[0] - prev[0], t[1] - prev[1], t[2] - prev[2])
        prev = t
        eye = [-sum(m[r][c] * t[r] for r in range(3)) for c in range(3)]
        print('  f=%-6d t=(%8.2f %8.2f %8.2f)%s  norm %.3f..%.3f  eye=(%9.2f %9.2f %9.2f)'
              % (fr, t[0], t[1], t[2], step, min(norms), max(norms), eye[0], eye[1], eye[2]))
        print('          rows [%7.3f %7.3f %7.3f | %8.2f] [%7.3f %7.3f %7.3f | %8.2f] [%7.3f %7.3f %7.3f | %8.2f]'
              % (m[0][0], m[0][1], m[0][2], m[0][3], m[1][0], m[1][1], m[1][2], m[1][3],
                 m[2][0], m[2][1], m[2][2], m[2][3]))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
