# logs_ap/_cur_entry.py - WHICH ENTRY'S SCRIPT IS THE FIELD'S OWN CONTAINER (2026-11-28, session 45).
#
# The dispatcher is handed 0x923E2410 every sampled frame (5z 27cn 55.4). Each entry (0x48 bytes at
# 0x81642F90) joins to a script id through its OWN +0x28 pointer into the BSS array (5z 27cn 53.3), and
# the script id names a container in the 211-container chain (5z 27cn 53.2). So: which entry/entries
# resolve to 0x923E2410? That is the static prediction the cursor dump must agree with.
#
# Offsets verified against box6's poke (5z 27cn 54.2): the three words it rewrote for entry 10 were
# 0x81643278/7C/80 = entry10(+0x18/+0x1C/+0x20) = the box half-extents.
import struct, sys
sys.path.insert(0, 'tools')
from dol_xref import Dol

dol = Dol()
LEN = dol.read(0x8074ED24, 512)
def oplen(op): return struct.unpack('>I', LEN[op*4:op*4+4])[0] if op*4+4 <= len(LEN) else 0

wins = list(range(0x92380000, 0x92410000, 0x10000))
blob = b''.join(open(r'build\recomp\memdump_f6000_%08X_10000.bin' % a, 'rb').read() for a in wins)
base = 0x92380000
def rb(a, n): return blob[a-base:a-base+n]

def parse(a):
    b = rb(a, 0xD0)
    if not b or len(b) < 0xD0: return None
    ident = struct.unpack('>I', b[0:4])[0]; mode = struct.unpack('>I', b[0xC:0x10])[0]
    count = struct.unpack('>I', b[0xCC:0xD0])[0]
    if ident > 0xFFFF or count > 4000 or mode > 64: return None
    p = a + 0xD0
    for i in range(count):
        cb = rb(p, 4)
        if not cb or len(cb) < 4: return None
        op = struct.unpack('>I', cb)[0]
        if op > 0x6C: return None
        L = oplen(op)
        if L <= 0 or not rb(p, L) or len(rb(p, L)) < L: return None
        p += L
    return dict(a=a, id=ident, count=count, end=p)

P = {}
for o in range(base, base+len(blob)-0xD0, 4):
    r = parse(o)
    if r: P[o] = r
n0, o0 = 0, 0
for o in P:
    n = 1; end = P[o]['end']
    while end in P: n += 1; end = P[end]['end']
    if n > n0: n0, o0 = n, o
chain = {}
cur = o0
top = []
while cur in P:
    c = P[cur]
    chain.setdefault(c['id'], []).append(c['a'])
    top.append(c)
    cur = c['end']
print('chain: %d containers, %d distinct ids (0x%X..0x%X)' % (n0, len(chain), min(chain), max(chain)))
print('first container 0x%08X, last 0x%08X' % (o0, top[-1]['a']))
byaddr = {c['a']: c for c in top}
FIELD = 0x923E2410
fc = byaddr.get(FIELD)
print('container 0x%08X: %s' % (FIELD, ('id 0x%02X, %d commands, ends 0x%08X' % (fc['id'], fc['count'], fc['end'])) if fc else 'NOT IN CHAIN'))

# entry table (probe 2's dump family; file name is its range 0x81642F90..0x81645790)
ET = open(r'logs_ap\memdump_scen3\memdump_f6000_81642F90_2800.bin', 'rb').read()
EB = 0x81642F90
D = open(r'build\recomp\memdump_f6000_809A0000_10000.bin', 'rb').read()
DB = 0x809A0000
def u32(a):
    if EB <= a < EB+len(ET): return struct.unpack('>I', ET[a-EB:a-EB+4])[0]
    if DB <= a < DB+len(D): return struct.unpack('>I', D[a-DB:a-DB+4])[0]
    return None
def f32(a):
    if EB <= a < EB+len(ET): return struct.unpack('>f', ET[a-EB:a-EB+4])[0]
    return None
def s32(a):
    v = u32(a)
    return None if v is None else struct.unpack('>i', struct.pack('>I', v))[0]

rows = []
for i in range(140):
    o = EB + i*0x48
    ptr = u32(o+0x28)
    sid = u32(ptr) if ptr else None
    rows.append(dict(i=i, eid=u32(o), x=f32(o+0x04), y=f32(o+0x08), z=f32(o+0x0C),
                     hx=f32(o+0x18), hy=f32(o+0x1C), hz=f32(o+0x20),
                     slot=s32(o+0x2C), ptr=ptr, sid=sid,
                     cont=(chain[sid][0] if sid in chain else None)))
print('entries: %d; sid in chain %d/140' % (len(rows), sum(1 for r in rows if r['cont'])))
hits = [r for r in rows if r['cont'] == FIELD]
print('\nentries whose OWN script resolves to 0x%08X: %s' % (FIELD, [(r['i'], hex(r['sid'])) for r in hits]))
for r in hits:
    print('  entry %3d eid %3d pos=(%.2f, %.2f, %.2f) ext=(%.2f, %.2f, %.2f) slot=%d ptr=0x%08X' % (
        r['i'], r['eid'], r['x'], r['y'], r['z'], r['hx'], r['hy'], r['hz'],
        r['slot'] if r['slot'] is not None else -999, r['ptr']))
print('\nfirst 14 entries (table order):')
for r in rows[:14]:
    print('  %3d eid %3d pos=(%8.2f,%8.2f,%8.2f) ext=(%5.2f,%5.2f,%5.2f) slot=%3d sid=%s cont=%s' % (
        r['i'], r['eid'], r['x'], r['y'], r['z'], r['hx'], r['hy'], r['hz'],
        r['slot'] if r['slot'] is not None else -999,
        '0x%02X' % r['sid'] if r['sid'] is not None else 'None',
        '0x%08X' % r['cont'] if r['cont'] else 'none'))
