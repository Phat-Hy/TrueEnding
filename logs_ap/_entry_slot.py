# logs_ap/_entry_slot.py - the walker's decision, decoded offline (2026-11-28, session 46).
#
# fn_80399148 walks the entry table *(scenarioData+0xE8) (140 entries x 0x48) and for each entry:
#   idx  = *(entry+0x2C); if idx < 0 use the entry index           (0x803992D4-0x803992E0)
#   slot = *(state+0x100) + idx*12                                 (0x803992E4-0x803992EC)
#   if *(slot) < 0  -> SKIP this entry                             (0x803992F0-0x803992F8)
#   sid  = (*(entry+0x28))[*(slot)]                                (0x803992FC-0x80399320)
#   node = tree_find(state+0x80, sid); if none -> SKIP             (0x80399304-0x803993A8)
#   container = state+0x64[sid/10000] + node->value; dispatch      (0x80399374-0x80399398)
#
# usage: python logs_ap/_entry_slot.py <entries.bin> <slots.bin> [<array-window.bin>]
import struct, sys, re

def u32(b, o):
    return struct.unpack_from('>I', b, o)[0]

def s32(b, o):
    return struct.unpack_from('>i', b, o)[0]

def wtok(path):
    m = re.search(r'memdump_f\d+_([0-9A-Fa-f]{8})_([0-9A-Fa-f]+)\.bin$', path)
    return (int(m.group(1), 16), len(open(path, 'rb').read())) if m else (0, 0)

def main():
    eb, sb = open(sys.argv[1], 'rb').read(), open(sys.argv[2], 'rb').read()
    ebase = wtok(sys.argv[1])[0]
    sbase = wtok(sys.argv[2])[0]
    awin = abase = None
    if len(sys.argv) > 3:
        awin = open(sys.argv[3], 'rb').read()
        abase = wtok(sys.argv[3])[0]
    print('entries @%08X (%d = 140 x 0x48)   slots @%08X (%d = 140 x 12)' % (ebase, len(eb), sbase, len(sb)))
    started, skipped, noarr = [], [], []
    rows = []
    for i in range(140):
        eo = i * 0x48
        idx = s32(eb, eo + 0x2C)
        use = idx if idx >= 0 else i
        so = use * 12
        if not (0 <= so + 12 <= len(sb)):
            rows.append((i, idx, use, None, None, None))
            continue
        word = s32(sb, so)
        arr = u32(eb, eo + 0x28)
        sid = None
        if arr and awin and abase <= arr < abase + len(awin) and word >= 0:
            ao = arr - abase + word * 4
            if 0 <= ao + 4 <= len(awin):
                sid = u32(awin, ao)
        rows.append((i, idx, use, word, arr, sid))
        if word >= 0:
            started.append(i)
    print('entries with slot word >= 0: %s' % started)
    print()
    print('%3s %6s %5s %7s %10s %6s' % ('eid', 'own+2C', 'slot#', 'word0', 'array', 'sid'))
    for (i, idx, use, word, arr, sid) in rows:
        if word is None or word < 0:
            continue
        print('%3d %6d %5d %7d %10s %6s' % (i, idx, use, word,
              ('%08X' % arr) if arr else '-', sid if sid is not None else '-'))
    # also show the negative-side summary: how many entries are -1 and at which slot
    neg = [r for r in rows if r[3] is not None and r[3] < 0]
    print()
    print('entries with slot word < 0 (skipped by 0x803992F4): %d of 140' % len(neg))

if __name__ == '__main__':
    main()
