# logs_ap/_dolphin_read2.py - the console's transition, deep: locate the scenario state object by its own
# pool pointer, read its fields, and check that the loaded scene file is still dg004_01.sc.
import struct, sys

RAW = r'logs_ap\keep\dolphin_state_raw.bin'
MEM1_OFF = 0xF69D96
d = open(RAW, 'rb').read()
MEM2_OFF = MEM1_OFF + 0x1800000
MEM1 = d[MEM1_OFF:MEM1_OFF + 0x1800000]
MEM2 = d[MEM2_OFF:MEM2_OFF + 0x4000000]


def rd(mv, base, a, n):
    o = a - base
    return mv[o:o + n]


def u32m(mv, base, a):
    return struct.unpack('>I', rd(mv, base, a, 4))[0]


M = lambda a: u32m(MEM1, 0x80000000, a)
X = lambda a: u32m(MEM2, 0x90000000, a)
mem = lambda a, n: (rd(MEM1, 0x80000000, a, n) if a < 0x90000000 else rd(MEM2, 0x90000000, a, n))

w = M(0x8087F430)
print('world = 0x%08X   flag +0x54F0 = %d   +0x5760 = 0x%08X' % (w, M(w + 0x54F0), M(w + 0x5760)))

# the scenario state holds the pool pointer at +0x64 (<- 5z 59.4).  Find it by that value.
pools = [0x92642568]
for pool in pools:
    needle = struct.pack('>I', pool)
    hits = []
    start = 0
    while True:
        i = MEM1.find(needle, start)
        if i < 0:
            break
        hits.append(0x80000000 + i)
        start = i + 1
    print('\nMEM1 words equal to the pool pointer 0x%08X: %s' % (pool, [hex(h) for h in hits[:8]]))
    for h in hits:
        base = h - 0x64
        if not (0x80000000 <= base < 0x9FFFFFFF):
            continue
        try:
            e8 = M(base + 0xE8)
            a0 = M(base + 0xA0)
            b0 = M(base + 0xB0)
        except Exception:
            continue
        print('  candidate state 0x%08X: +0x8C=%d +0x90=0x%08X +0x94=0x%08X +0xA0=%d +0xA4=%d +0xE8=0x%08X' %
              (base, M(base + 0x8C), M(base + 0x90), M(base + 0x94), a0, M(base + 0xA4), e8))
        scen = M(base + 0x88)
        if 0x80000000 <= scen < 0xA0000000:
            print('      +0x88 scenarioData=0x%08X: +0xE4 count=%d +0xE8 entries=0x%08X +0xFC slots=%d +0x100 slotbase=0x%08X' %
                  (scen, M(scen + 0xE4), M(scen + 0xE8), M(scen + 0xFC), M(scen + 0x100)))
        print('      +0x64 pool=0x%08X  +0x80 registry root=0x%08X' % (M(base + 0x64), M(base + 0x80)))

# is the loaded scene file the same one (dg004_01.sc)?  container table head: 6, 0xE4, 0xE4, then (1, 0x730)
pool = 0x92642568
words = [X(pool + 4 * i) for i in range(8)]
print('\npool head: ' + ' '.join('%08X' % v for v in words))
f = lambda a: struct.unpack('>f', mem(a, 4))[0]
# resource names near the loader buffers, to see whether a new scene was requested
needle = b'game_scene/'
hits = []
start = 0
while True:
    i = d.find(needle, start)
    if i < 0:
        break
    hits.append(i)
    start = i + 1
print('"game_scene/" occurrences in RAM: %d' % len(hits))
for h in hits[:6]:
    if MEM1_OFF <= h < MEM1_OFF + 0x1800000:
        g = 0x80000000 + h - MEM1_OFF
    elif MEM2_OFF <= h < MEM2_OFF + 0x4000000:
        g = 0x90000000 + h - MEM2_OFF
    else:
        g = -1
    s = d[h:h + 48].split(b'\x00')[0]
    print('  0x%08X %r' % (g, s.decode('latin-1', 'replace')))
