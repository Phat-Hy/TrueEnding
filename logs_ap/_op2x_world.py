# logs_ap/_op2x_world.py - read the transition request and the gate variables out of the manager dumps.
# Dump: 0x8116C000, 0x700 bytes = world manager + 0x4E40 .. +0x5540, where world = *(0x8087F430) = 0x811671C0.
#   world+0x54F0   start/reload pending flag (1 = start, 2 = reload); world_startMapTransition sets 1
#   var0(id) = u32 @ world+0x50E4 + id*4     (kind 0, local flags)
#   var1(id) = u32 @ world+0x10E4 + id*4     (kind 1, global flags)
# The pending request BLOCK is *(world+0x5620) - outside this range; only the flag is read here.
import struct, sys

BASE = 0x8116C000
W = 0x811671C0
SPAN = BASE - W          # 0x4E40: dump offset = world offset - 0x4E40


def load(frame):
    return open('build/recomp/memdump_f%d_8116C000_700.bin' % frame, 'rb').read()


def w(d, a):
    o = a - SPAN
    if o < 0 or o + 4 > len(d):
        return None
    return struct.unpack_from('>I', d, o)[0]


def fmt(v):
    return '--------' if v is None else ('%08X' % v)


frames = [int(x) for x in sys.argv[1:]] or [2000, 2079, 2163, 2300]
for f in frames:
    try:
        d = load(f)
    except FileNotFoundError:
        print('frame %d: no dump' % f)
        continue
    print('== f%d ==' % f)
    print('  world+0x54F0  transition flag = %s' % fmt(w(d, 0x54F0)))
    print('  world+0x5514..0x5538 = ' + ' '.join(fmt(w(d, 0x5514 + 4 * i)) for i in range(10)))
    print('  var1(1000) = %s   var0(0) = %s   var0(5) [container 0x17 cmd1 gate] = %s' %
          (fmt(w(d, 0x10E4 + 1000 * 4)), fmt(w(d, 0x50E4)), fmt(w(d, 0x50E4 + 5 * 4))))
    print('  var0(0..9) = ' + ' '.join(fmt(w(d, 0x50E4 + i * 4)) for i in range(10)))
    print('  var1(0..9) = ' + ' '.join(fmt(w(d, 0x10E4 + i * 4)) for i in range(10)))
