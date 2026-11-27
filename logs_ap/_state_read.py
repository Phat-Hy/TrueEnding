"""_state_read.py - read the scenario state object out of a TLS_DUMP_AT_PC dump of fn_80399148's r3.

The dump is `build/recomp/atpc_80399148_<n>_<addr>.bin`, 0x100 bytes taken at the function entry, so it
starts at the state object's byte 0. Fields (5z 27cn 53/54):

  +0xE4  entry count            +0xE8  entries pointer (0x81642F90 in the no-save family)
  +0x88  a pointer the walker dereferences to reach the scenario data
  +0xF4  THE SLOT CURSOR - only this slot record may run, and slot records are state+0x100+idx*12

Guest memory is BIG-endian; every word here is %08X of a >I read.
"""
import glob
import struct


def f32(v):
    return struct.unpack('>f', struct.pack('>I', v))[0]


for path in sorted(glob.glob(r'build\recomp\atpc_80399148_*_*.bin')):
    d = open(path, 'rb').read()
    base = int(path.rsplit('_', 1)[1].split('.')[0], 16)
    print('%s  (%d bytes at 0x%08X)' % (path, len(d), base))

    def w(off):
        return struct.unpack('>I', d[off:off + 4])[0] if off + 4 <= len(d) else None

    for off, name in ((0x00, 'vptr'), (0x88, 'scenarioData?'), (0xE0, '?+E0'), (0xE4, 'count'),
                      (0xE8, 'entries'), (0xEC, '?+EC'), (0xF0, '?+F0'), (0xF4, 'CURSOR'),
                      (0xF8, '?+F8'), (0xFC, '?+FC')):
        v = w(off)
        if v is None:
            continue
        extra = ''
        if name == 'count':
            extra = '  (%d entries)' % v
        print('  +0x%02X  %08X  %14.4f%s' % (off, v, f32(v), extra))

    cur = w(0xF4)
    if cur:
        idx = (cur - base - 0x100) // 12 if cur > base else None
        print('  cursor 0x%08X -> slot index %s (state+0x100+idx*12)' % (cur, idx if idx is not None else '?'))
    ent = w(0xE8)
    if ent:
        print('  entries 0x%08X  (entry 10 would be 0x%08X)' % (ent, ent + 10 * 0x48))
