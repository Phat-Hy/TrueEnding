# logs_ap/_steps_read.py - read the per-entry step records at state+0x100 = 0x81841FB0.
# 60.5 read this dump as "entry 10 = 0, entry 7 = -1" out of 0x690 bytes, i.e. **12 bytes per entry**
# (140 * 12 = 0x690), so a record is {step, 0, -1.0f} and the step is word 12*i.  A failing scan is -1.
import struct, sys

BASE = 0x81841FB0
STRIDE = 12
INTERESTING = {4: 'ids [0B,DE]', 10: 'ids [17]', 23: 'ids [4F]', 44: 'ids [1D]', 136: 'ids [E1]', 137: 'ids [E2]'}

for f in [int(x) for x in sys.argv[1:]] or [2500, 3500, 4500]:
    p = 'build/recomp/memdump_f%d_81841FB0_230.bin' % f
    try:
        d = open(p, 'rb').read()
    except FileNotFoundError:
        print('frame %d: no dump' % f)
        continue
    n = len(d) // STRIDE
    step = [struct.unpack_from('>I', d, STRIDE * i)[0] for i in range(n)]
    print('== f%d ==  %d entry records of 12 bytes' % (f, n))
    print('   entries 0-13 steps: ' + ' '.join('-' if s == 0xFFFFFFFF else '%02X' % s for s in step[:14]))
    for i, tag in INTERESTING.items():
        if i < n:
            s = step[i]
            print('   entry %3d (%s) = %s' % (i, tag, 'FAIL(-1)' if s == 0xFFFFFFFF else '%02X' % s))
        else:
            print('   entry %3d (%s) = outside this dump' % (i, tag))
    live = [(i, s) for i, s in enumerate(step) if s != 0xFFFFFFFF]
    print('   %d non-failing entries: %s' % (len(live), ' '.join('%d:%02X' % (i, s) for i, s in live)))
