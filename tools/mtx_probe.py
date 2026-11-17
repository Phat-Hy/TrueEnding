"""mtx_probe.py - read the matrices a `TLS_DUMP_AT_PC` probe took at `GXLoadPosMtxImm`.

WHY THIS EXISTS (2026-11-17, thirteenth session): the player's own world position is the one
instrument phase 6 is missing (dossier 5z 27ao), and the *camera* is the cheap proxy for it - the
camera follows the player and its view matrix is uploaded to GX every frame by guest code, so
`TLS_DUMP_AT_PC='80618350:r3:30:N:<frame>'` records it with no rebuild and no guess about a heap
address (`GXLoadPosMtxImm` is not intercepted, so its lifted body really dispatches).

Each hit writes `build/recomp/atpc_80618350_<n>_<addr>.bin` (0x30 bytes: three rows of four floats,
BIG-ENDIAN) and prints the registers.  This tool pairs the two: it reads the dump files in hit order,
takes the matrix id from the log's `r4`, and reports for every matrix

  * its 3x3 orthonormality (a camera/view matrix is orthonormal on the left block, a model matrix
    often carries scale),
  * its translation (the 12th..10th floats, depending on layout), and
  * the camera EYE it implies, `eye = -R^T * t` - for the view matrix this is the camera's world
    position, which is the number a navigation run needs.

Usage:
    python tools/mtx_probe.py --log logs_ap/p8_camprobe1.log
"""
import argparse
import glob
import io
import os
import re
import struct


def rowmajor3x4(d):
    """Three rows of four floats, big-endian, as the guest stores a GX position matrix."""
    return [list(struct.unpack('>4f', d[r * 16:(r + 1) * 16])) for r in range(3)]


def orthonormal(m):
    rows = [m[r][:3] for r in range(3)]
    norms = [sum(v * v for v in r) ** 0.5 for r in rows]
    dots = [abs(sum(rows[a][i] * rows[b][i] for i in range(3)))
            for a in range(3) for b in range(a + 1, 3)]
    return min(norms), max(norms), max(dots)


def eye_from_view(m):
    """eye = -R^T * t for a row-major view matrix (world -> camera)."""
    t = [m[r][3] for r in range(3)]
    return [-sum(m[r][c] * t[r] for r in range(3)) for c in range(3)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--log', default='logs_ap/p8_camprobe1.log')
    ap.add_argument('--dir', default='build/recomp')
    ap.add_argument('--top', type=int, default=40)
    args = ap.parse_args()

    hits = []
    if os.path.exists(args.log):
        for line in io.open(args.log, encoding='utf-8', errors='replace'):
            m = re.search(r'\[DumpAtPc\] pc=0x80618350 frame=(\d+) r3=(0x[0-9A-Fa-f]+) r4=(0x[0-9A-Fa-f]+) '
                          r'r5=(0x[0-9A-Fa-f]+) r6=(0x[0-9A-Fa-f]+) r7=(0x[0-9A-Fa-f]+) r8=(0x[0-9A-Fa-f]+) '
                          r'r9=(0x[0-9A-Fa-f]+) lr=0x([0-9A-Fa-f]+)', line)
            if m:
                hits.append(dict(frame=int(m.group(1)), r3=int(m.group(2), 16), id=int(m.group(3), 16),
                                 r5=int(m.group(4), 16), r6=int(m.group(5), 16), r7=int(m.group(6), 16),
                                 r8=int(m.group(7), 16), r9=int(m.group(8), 16), lr=int(m.group(9), 16)))

    files = {}
    for path in glob.glob(os.path.join(args.dir, 'atpc_80618350_*.bin')):
        m = re.search(r'atpc_80618350_(\d+)_([0-9A-Fa-f]+)\.bin$', path)
        if m:
            files[int(m.group(1))] = (int(m.group(2), 16), open(path, 'rb').read())

    if not files:
        print('no atpc_80618350_*.bin in %s' % args.dir)
        return 1

    print('hits in log: %d   dumps on disk: %d' % (len(hits), len(files)))
    shown = 0
    for n in sorted(files):
        addr, data = files[n]
        if len(data) < 48:
            print('  #%-3d %s: %d bytes (short)' % (n, hex(addr), len(data)))
            continue
        m = rowmajor3x4(data)
        lo, hi, dot = orthonormal(m)
        t = [m[r][3] for r in range(3)]
        eye = eye_from_view(m)
        h = hits[n] if n < len(hits) else {}
        print('  #%-3d f=%-6d addr=0x%08X id=%-3d lr=0x%08X  norms %.3f..%.3f dot %.3f'
              % (n, h.get('frame', -1), addr, h.get('id', -1), h.get('lr', 0), lo, hi, dot))
        print('        rows  [%7.3f %7.3f %7.3f | %8.3f] [%7.3f %7.3f %7.3f | %8.3f] [%7.3f %7.3f %7.3f | %8.3f]'
              % (m[0][0], m[0][1], m[0][2], m[0][3], m[1][0], m[1][1], m[1][2], m[1][3],
                 m[2][0], m[2][1], m[2][2], m[2][3]))
        print('        t=(%8.3f %8.3f %8.3f)  eye=(%9.3f %9.3f %9.3f)'
              % (t[0], t[1], t[2], eye[0], eye[1], eye[2]))
        shown += 1
        if shown >= args.top:
            break
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
