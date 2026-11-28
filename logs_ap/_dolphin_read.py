# logs_ap/_dolphin_read.py - read guest memory out of the decompressed Dolphin savestate.
# MEM1 base (guest 0x80000000) is located by the DOL's own text[1] bytes; MEM2 (guest 0x90000000) is taken
# to follow it (Memory::DoState writes m_pRAM then m_pEXRAM).  Everything is little-endian? NO: the guest is
# a big-endian PowerPC - the emulated RAM holds big-endian data, so read big-endian.
import struct, sys

RAW = r'logs_ap\keep\dolphin_state_raw.bin'
MEM1_OFF = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0xF69D96
d = open(RAW, 'rb').read()
MEM2_OFF = MEM1_OFF + 0x1800000

def mem(a, n):
    if 0x80000000 <= a < 0x80000000 + 0x1800000:
        o = MEM1_OFF + (a - 0x80000000)
    elif 0x90000000 <= a < 0x90000000 + 0x4000000:
        o = MEM2_OFF + (a - 0x90000000)
    else:
        raise ValueError('addr 0x%08X outside RAM' % a)
    return d[o:o + n]

def u32(a):
    return struct.unpack('>I', mem(a, 4))[0]

def f32(a):
    return struct.unpack('>f', mem(a, 4))[0]

def cstr(a, n=64):
    s = mem(a, n).split(b'\x00')[0]
    return s.decode('latin-1', 'replace')

print('raw 0x%X  MEM1@0x%X  MEM2@0x%X' % (len(d), MEM1_OFF, MEM2_OFF))
w = u32(0x8087F430)
print('world manager *(0x8087F430) = 0x%08X' % w)
if not (0x80000000 <= w < 0xA0000000):
    print('  (not a RAM pointer - aborting the world reads)')
    sys.exit(0)
print('  world+0x54F0  transition flag = %d' % u32(w + 0x54F0))
print('  world+0x5760  map state word  = %d' % u32(w + 0x5760))
print('  world+0x5620  pending block ptr = 0x%08X' % u32(w + 0x5620))
p = u32(w + 0x5620)
if 0x80000000 <= p < 0xA0000000:
    print('    block+0x48=%d +0x4C=%d +0x54=%d +0x58=%d +0x5C=0x%08X +0x6C=0x%08X +0x70=0x%08X +0x74=%f' %
          (u32(p + 0x48), u32(p + 0x4C), u32(p + 0x54), u32(p + 0x58), u32(p + 0x5C), u32(p + 0x6C),
           u32(p + 0x70), f32(p + 0x74)))
print('  var1(1000) phase = %d' % u32(w + 0x10E4 + 1000 * 4))
for i in (0, 5, 27, 28, 30, 45, 46, 140, 290):
    print('  var0(%-3d) = %d      var1(%-3d) = %d' % (i, u32(w + 0x50E4 + i * 4), i, u32(w + 0x10E4 + i * 4)))

# where is the scene pool?  its 12-byte header is 00000006 000000E4 000000E4
hdr = b'\x00\x00\x00\x06\x00\x00\x00\xe4\x00\x00\x00\xe4'
hits = [i for i in range(len(d)) if d.startswith(hdr, i)]
print('\nscene-pool headers in the state: %s' % [hex(h) for h in hits[:6]])
for h in hits[:3]:
    if MEM1_OFF <= h < MEM1_OFF + 0x1800000:
        print('  buffer 0x%X -> guest 0x%08X (MEM1)' % (h, 0x80000000 + h - MEM1_OFF))
    elif MEM2_OFF <= h < MEM2_OFF + 0x4000000:
        print('  buffer 0x%X -> guest 0x%08X (MEM2)' % (h, 0x90000000 + h - MEM2_OFF))
