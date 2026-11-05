"""Diff the two states' frame-2022 FIFO captures (5c.46 AP-DM round 9).

The hash says WHICH frame diverges; this says WHAT diverges in it, from the instrument in
`recomp/gx_pipeline.c` (`TLS_FIFO_DUMP=<frame>,<path>` writes `<path>` = every FIFO byte the
pipeline consumed in that frame, and `<path>.draws` = one line per primitive with the guest pc/lr
that emitted it, the frame offset, primitive type, vertex count, PN matrix and first vertex).

    python docs/apdm_tools/fifo_dump_diff.py logs_ap/fifoA_2022.bin logs_ap/fifoB_2022.bin

It reports, in this order:
  1. the two byte counts (against the `[FifoHash]` line for the same frame - the dump is the same
     byte set the hash counted, so a mismatch means the instrument missed a consumption point);
  2. the first differing byte offset with 24 bytes of context from each side;
  3. the first differing draw-trace line (aligned by index), with five lines of context - a state
     that draws one model fewer differs by ONE line here, and the line carries the guest pc.
"""
import sys
import pathlib


def read_bytes(p):
    p = pathlib.Path(p)
    return p.read_bytes() if p.exists() else None


def read_lines(p):
    p = pathlib.Path(str(p) + '.draws')
    return p.read_text(encoding='utf-8', errors='replace').splitlines() if p.exists() else []


def hexdump(b, off, n=24):
    lo = max(0, off - 4)
    return ' '.join('%02X' % x for x in b[lo:lo + n])


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return 2
    a_path, b_path = sys.argv[1], sys.argv[2]
    a = read_bytes(a_path)
    b = read_bytes(b_path)
    if a is None or b is None:
        print('missing dump: A=%s B=%s' % (a is not None, b is not None))
        return 1

    print('A %s  %d byte(s)' % (a_path, len(a)))
    print('B %s  %d byte(s)' % (b_path, len(b)))
    print('difference in size: %+d byte(s) (A - B)' % (len(a) - len(b)))

    n = min(len(a), len(b))
    first = -1
    for i in range(n):
        if a[i] != b[i]:
            first = i
            break
    if first < 0:
        if len(a) == len(b):
            print('the two dumps are BYTE-IDENTICAL')
        else:
            print('the two dumps agree on the first %d byte(s); B ends early' % n)
            first = n
    else:
        print('first differing byte: offset %d (0x%X)' % (first, first))
        print('  A: %s' % hexdump(a, first))
        print('  B: %s' % hexdump(b, first))
    lo = max(0, first - 32)
    print('  A[%d..%d]: %s' % (lo, first + 32, hexdump(a, lo, first + 32 - lo)))
    print('  B[%d..%d]: %s' % (lo, first + 32, hexdump(b, lo, first + 32 - lo)))

    da, db = read_lines(a_path), read_lines(b_path)
    if not da and not db:
        print('no draw traces found (expected <path>.draws beside each dump)')
        return 0
    print('draw trace: A %d line(s), B %d line(s)' % (len(da), len(db)))
    m = min(len(da), len(db))
    di = -1
    for i in range(m):
        if da[i] != db[i]:
            di = i
            break
    if di < 0:
        if len(da) == len(db):
            print('the two draw traces are IDENTICAL')
            return 0
        di = m
        print('draw traces agree on the first %d line(s); the shorter one ends' % m)
    else:
        print('first differing draw line: index %d' % di)
    for j in range(max(0, di - 5), min(m, di + 6)):
        mark = '>>' if j == di else '  '
        print('%s A[%d] %s' % (mark, j, da[j] if j < len(da) else '<end>'))
        if j == di:
            for k in range(max(0, di - 5), min(m, di + 6)):
                print('   B[%d] %s' % (k, db[k] if k < len(db) else '<end>'))
            break
    # Where the draw sets diverge in CONTENT rather than index: the counts are usually the same
    # until the first missing model, and the missing model shifts every later index by one.
    print()
    print('A draw lines after the divergence: %d, B: %d' % (len(da) - di, len(db) - di))
    return 0


if __name__ == '__main__':
    sys.exit(main())
