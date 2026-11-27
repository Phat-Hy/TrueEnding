# logs_ap/_op2x_state.py - read the walk's own stop point out of the r3 state dumps.
# At 0x8039CF8C entry the walker has just finished the PREVIOUS pass; state+0x90 is the command pointer
# it set at the top of that pass's loop (`stw r27, 0x90(r26)` at 0x8039D0B0), i.e. the last command the
# previous pass began.  state+0x94 is the container it was walking, state+0xA0 the entry id.
import glob, struct, re

rows = []
for p in glob.glob('build/recomp/atpc_8039CF8C_*_815C16C0.bin'):
    n = int(re.search(r'atpc_8039CF8C_(\d+)_', p).group(1))
    d = open(p, 'rb').read()
    if len(d) < 0xC0:
        continue
    g = lambda o: struct.unpack_from('>I', d, o)[0]
    rows.append((n, g(0x90), g(0x94), g(0x8C), g(0xA0), g(0xA4), g(0xE8) if len(d) >= 0xEC else 0))
rows.sort()
print('N   state+90 (last command)  +94 container  +8C latch  +A0 eid  +A4 slot')
for n, c, cont, lat, eid, slot in [(r[0], r[1], r[2], r[3], r[4], r[5]) for r in rows]:
    off = ''
    if cont and 0x92300000 <= c <= 0x92400000:
        off = '  (container+0x%X)' % (c - cont)
    print('%2d  %08X%s  %08X  %X  %d  %d' % (n, c, off, cont, lat, eid, slot))
