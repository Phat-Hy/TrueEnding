# logs_ap/_dolphin_read3.py - who holds the pool pointer, and what is the loader doing, at the console's fade?
import struct, sys

RAW = r'logs_ap\keep\dolphin_state_raw.bin'
MEM1_OFF = 0xF69D96
d = open(RAW, 'rb').read()
MEM2_OFF = MEM1_OFF + 0x1800000
MEM1 = d[MEM1_OFF:MEM1_OFF + 0x1800000]
MEM2 = d[MEM2_OFF:MEM2_OFF + 0x4000000]


def u1(a):
    return struct.unpack('>I', MEM1[a - 0x80000000:a - 0x80000000 + 4])[0]


def u2(a):
    return struct.unpack('>I', MEM2[a - 0x90000000:a - 0x90000000 + 4])[0]


POOL = 0x92642568
for name, mv, base, rd in (('MEM1', MEM1, 0x80000000, u1), ('MEM2', MEM2, 0x90000000, u2)):
    needle = struct.pack('>I', POOL)
    hits = []
    s = 0
    while True:
        i = mv.find(needle, s)
        if i < 0:
            break
        hits.append(base + i)
        s = i + 1
    print('%s: %d word(s) == pool 0x%08X -> %s' % (name, len(hits), POOL, [hex(h) for h in hits[:8]]))
    for h in hits[:4]:
        ctx = [rd(h + 4 * k) for k in range(-4, 5)]
        print('   at 0x%08X ctx[-4..4] = %s' % (h, ' '.join('%08X' % v for v in ctx)))

# every "dg004_01" name and the 40 bytes before it (the loader request struct often holds the name)
for pat in (b'dg004_01', b'.sc\x00'):
    i = 0
    print('\n%s occurrences:' % pat)
    n = 0
    while n < 6:
        i = d.find(pat, i)
        if i < 0:
            break
        if MEM1_OFF <= i < MEM1_OFF + 0x1800000:
            g = 0x80000000 + i - MEM1_OFF
        elif MEM2_OFF <= i < MEM2_OFF + 0x4000000:
            g = 0x90000000 + i - MEM2_OFF
        else:
            g = -1
        print('  0x%08X %r  (prev: %s)' % (g, d[i:i + 32].split(b'\x00')[0].decode('latin-1', 'replace'),
                                           ' '.join('%08X' % w for w in struct.unpack('>6I', d[i - 24:i]))))
        i += 1
        n += 1
