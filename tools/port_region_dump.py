"""Print a region's instructions with the chunk's own decrements and transfer kinds, for reading
control flow by hand.

    python tools/port_region_dump.py 0x802371BC [lo] [hi]
"""
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import port_split_bl as P

pc = int(sys.argv[1], 16)
lo = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0
hi = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0xFFFFFFFF
ch = P.Chunks()
mem, ex, calls, ys, bad = P.region_of(ch, pc)
dc = ch.downcounts(P.chunk_base(pc))
tr = {t.site: t for t in ch.transfers(P.chunk_base(pc))}
heads = {h: s for s, _m, h, _c in ys}
for a, m, o in mem:
    if not (lo <= a <= hi):
        continue
    tag = ''
    if a in dc:
        tag += ' [dc %d]' % dc[a]
    if a in tr:
        tag += ' [%s]' % tr[a].kind
    if a in heads:
        tag += ' [HEAD]'
    print('  %08X  %-8s %-30s%s' % (a, m, o, tag))
print('exits:', [(hex(a), k, hex(t)) for a, k, t, c in ex])
print('yields:', [(hex(a), m, hex(h), 'cond' if c else 'always') for a, m, h, c in ys])
print('calls:', [(hex(s), hex(t)) for s, t in calls])
