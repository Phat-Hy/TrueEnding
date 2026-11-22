"""mem_diff.py - find the first 64 KB of GUEST MEMORY that differs between two runs.

WHY THIS EXISTS (2026-11-22, twenty-third session, dossier 5z 27ch).

`5z 27cg` localised a divergence to a single frame - f1 955, inside `cmpr_encodeBlock` - and showed
it is a **data** difference: the entering architectural state, the control flow (`pc`/`lr`), the block
count and the timebase were all identical, and only the exit state differed. So the guest *read* a
value that differed, and the question became "which bytes".

The answer needed an instrument, because `TLS_MEM_DUMP_BIN` is capped at **4 ranges x 64 KB**
(256 KB/frame) against MEM1's 64 MB in this runner - three orders of magnitude short, so "dump it
and diff it" was never available. `TLS_MEM_TRACE=<from>:<to>` prints one digest per 64 KB chunk of
MEM1 and MEM2 per frame; this tool turns two such traces into an address.

Chunk layout, matching the runner's own mapping: chunk i of MEM1 is guest address
`0x80000000 + i*65536`, chunk j of MEM2 is `0x90000000 + j*65536`.

Usage:
    python tools/mem_diff.py --a logs_ap/nav_m1.log --b logs_ap/nav_m2.log
    python tools/mem_diff.py --a A --b B --frames 1955:1960 --limit 20
"""
import argparse
import io
import re
import sys

MEM_RE = re.compile(r'^\[MEM\] f=(?P<f>\d+) n1=(?P<n1>\d+) n2=(?P<n2>\d+)(?P<h>(?: [0-9a-f]{16})+)$')
MEM1_BASE = 0x80000000
MEM2_BASE = 0x90000000
CHUNK = 65536


def load(path):
    rows = {}
    for line in io.open(path, encoding='utf-8', errors='replace'):
        m = MEM_RE.match(line.strip())
        if not m:
            continue
        rows[int(m.group('f'))] = (int(m.group('n1')), int(m.group('n2')), m.group('h').split())
    return rows


def addr_of(idx, n1):
    """Guest address of chunk `idx` in the concatenated MEM1||MEM2 layout the runner prints."""
    if idx < n1:
        return MEM1_BASE + idx * CHUNK, 'MEM1'
    return MEM2_BASE + (idx - n1) * CHUNK, 'MEM2'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--a', required=True)
    ap.add_argument('--b', required=True)
    ap.add_argument('--frames', default='', help='restrict to a window, e.g. 1955:1960')
    ap.add_argument('--limit', type=int, default=15, help='max differing chunks to print per frame')
    args = ap.parse_args()

    a, b = load(args.a), load(args.b)
    print(f'{args.a}: {len(a)} [MEM] frame(s)')
    print(f'{args.b}: {len(b)} [MEM] frame(s)')
    if not a or not b:
        print('\nnothing to compare - was TLS_MEM_TRACE armed in both runs?')
        return 2

    lo, hi = None, None
    if args.frames:
        p = args.frames.split(':')
        lo = int(p[0])
        hi = int(p[1]) if len(p) > 1 else lo

    common = sorted(set(a) & set(b))
    if lo is not None:
        common = [f for f in common if lo <= f <= hi]
    if not common:
        print('\nno common frames in range')
        return 2

    first = None
    for f in common:
        n1, n2, ha = a[f]
        m1, m2, hb = b[f]
        if (n1, n2) != (m1, m2) or ha != hb:
            first = f
            break

    if first is None:
        print(f'\nIDENTICAL in every chunk at all {len(common)} common frame(s) '
              f'(f{common[0]}..f{common[-1]})')
        return 0

    n1, n2, ha = a[first]
    _, _, hb = b[first]
    diffs = [i for i in range(min(len(ha), len(hb))) if ha[i] != hb[i]]
    print(f'\nFIRST FRAME WITH A MEMORY DIFFERENCE: f{first}  '
          f'({len(diffs)} of {len(ha)} chunk(s) differ)')
    for i in diffs[:args.limit]:
        addr, region = addr_of(i, n1)
        print(f'  chunk {i:5d}  {region}  0x{addr:08X}..0x{addr + CHUNK - 1:08X}   '
              f'A={ha[i]}  B={hb[i]}')
    if len(diffs) > args.limit:
        print(f'  ... {len(diffs) - args.limit} more')

    # Which frame first differs tells the reader whether the write happened during it or before.
    print(f'\nper-frame differing chunk counts (f{common[0]}..f{common[-1]}):')
    for f in common:
        n1f, _, h1 = a[f]
        _, _, h2 = b[f]
        nd = sum(1 for i in range(min(len(h1), len(h2))) if h1[i] != h2[i])
        print(f'  f{f}: {nd}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
