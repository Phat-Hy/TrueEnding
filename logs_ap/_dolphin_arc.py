# logs_ap/_dolphin_arc.py - the three console states side by side: was the scene POOL reallocated by the
# transition (a reload) and does the loader still hold dg004_01.sc?
import sys
sys.path.insert(0, 'tools')
from dolphin_state import State, MEM2_BASE, MEM1_BASE

HDR = b'\x00\x00\x00\x06\x00\x00\x00\xe4\x00\x00\x00\xe4'
for name in ('s01', 's02', 's03'):
    st = State('logs_ap/keep/dolphin_SLSEXJ.%s.sav' % name)
    pools = st.find(HDR)
    w = st.u32(0x8087F430)
    names = st.find(b'game_scene/dg004_01.sc')
    other = st.find(b'game_scene/')
    print('%s: flag=%d phase=%d pool header(s)=%s  "dg004_01.sc" @ %s  "game_scene/" x%d' %
          (name, st.u32(w + 0x54F0), st.u32(w + 0x10E4 + 4000), [hex(p) for p in pools],
           [hex(a) for a in names], len(other)))
    # the scenario state holds the pool pointer at +0x64; report any word equal to each pool address
    for p in pools:
        holder = st.find(p.to_bytes(4, 'big'))
        print('   pool 0x%08X referenced by %s' % (p, [hex(a) for a in holder[:4]]))
