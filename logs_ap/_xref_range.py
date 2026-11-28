# logs_ap/_xref_range.py - list every `lis`+`addi/ori` pair in the DOL text whose computed address falls in a
# given range.  dol_static.py find only matches a word *stored* in data; code that materialises a static
# table's address does it with a hi/lo pair, which is what this finds.
import struct
import sys

sys.path.insert(0, 'tools')
import dol_static as DS

lo = int(sys.argv[1], 16)
hi = int(sys.argv[2], 16)
dol = open('orig/main.dol', 'rb').read()
text = [(v, s, o) for v, s, o, n in DS.SECTIONS if n.startswith('text')]
hits = []
for vaddr, size, off in text:
    n = size // 4
    ws = [struct.unpack_from('>I', dol, off + 4 * i)[0] for i in range(n)]
    for i, w in enumerate(ws):
        if (w >> 26) != 15:            # lis
            continue
        rd = (w >> 21) & 31
        base = (w & 0xFFFF) << 16
        for k in range(1, 9):
            if i + k >= n:
                break
            w2 = ws[i + k]
            op = w2 >> 26
            if op in (14, 24) and ((w2 >> 16) & 31) == rd:
                imm = w2 & 0xFFFF
                if op == 14 and (imm & 0x8000):
                    imm -= 0x10000
                tgt = (base + imm) & 0xFFFFFFFF
                if lo <= tgt <= hi:
                    hits.append((vaddr + 4 * (i + k), tgt, vaddr + 4 * i, op))
                break
            if op in (32, 36) and ((w2 >> 16) & 31) == rd and (w2 & 0xFFFF) in range(lo & 0xFFFF, (hi & 0xFFFF) + 4):
                hits.append((vaddr + 4 * (i + k), (base + (w2 & 0xFFFF)) & 0xFFFFFFFF, vaddr + 4 * i, op))
                break
print('%d hit(s) for 0x%08X..0x%08X' % (len(hits), lo, hi))
for site, tgt, lis_at, op in hits[:40]:
    print('  0x%08X -> 0x%08X  (lis at 0x%08X, op %d)' % (site, tgt, lis_at, op))
