"""_poke_diff.py - what did a TLS_POKE actually change, and did it persist?

Compares the three memdumps a poke run takes (before / just after / later) and prints
  * the world at the poked address before the write (is it still the entry we decoded?),
  * every 4-byte word that changed, with float interpretations,
  * whether the change is still there in the last dump.

Usage: python logs_ap/_poke_diff.py [poked_addr_hex] [base_hex]
"""
import struct
import sys

ADDR = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x81643264
BASE = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x81640000
FRAMES = (4999, 5001, 5500)


def load(fr):
    return open(r'build\recomp\memdump_f%d_%08X_10000.bin' % (fr, BASE), 'rb').read()


def words(d, a, n):
    o = a - BASE
    return [struct.unpack('>I', d[o + 4 * i:o + 4 * i + 4])[0] for i in range(n)]


def f32(v):
    return struct.unpack('>f', struct.pack('>I', v))[0]


d0, d1, d2 = (load(f) for f in FRAMES)
print('dumps %s: %d bytes each' % (FRAMES, len(d0)))

print('\n-- the address before the poke (f%d), 8 words from -0x10:' % FRAMES[0])
for k in range(-4, 4):
    a = ADDR + 4 * k
    v = words(d0, a, 1)[0]
    mark = '  <== poked' if a == ADDR else ''
    print('  %08X  %08X  %14.4f%s' % (a, v, f32(v), mark))

print('\n-- words that CHANGED between f%d and f%d:' % (FRAMES[0], FRAMES[1]))
changed = []
for i in range(0, len(d0), 4):
    if d0[i:i + 4] != d1[i:i + 4]:
        changed.append(BASE + i)
print('  %d word(s) changed' % len(changed))
for a in changed[:24]:
    b = words(d0, a, 1)[0]
    n = words(d1, a, 1)[0]
    print('  %08X  %08X (%12.4f) -> %08X (%12.4f)' % (a, b, f32(b), n, f32(n)))

print('\n-- persistence at the poked address:')
for a in (ADDR,):
    print('  f%d %08X (%10.4f)   f%d %08X (%10.4f)' % (
        FRAMES[0], words(d0, a, 1)[0], f32(words(d0, a, 1)[0]),
        FRAMES[2], words(d2, a, 1)[0], f32(words(d2, a, 1)[0])))
