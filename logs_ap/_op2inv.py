import struct, sys
sys.path.insert(0,'tools')
from dol_xref import Dol
dol=Dol(); LEN=dol.read(0x8074ED24,512)
def oplen(op): return struct.unpack('>I',LEN[op*4:op*4+4])[0] if op*4+4<=len(LEN) else 0
wins=list(range(0x92380000,0x92410000,0x10000))
blob=b''.join(open(r'build\recomp\memdump_f6000_%08X_10000.bin'%a,'rb').read() for a in wins)
base=0x92380000
def rb(a,n): return blob[a-base:a-base+n]
def parse(a):
    b=rb(a,0xD0)
    if not b or len(b)<0xD0: return None
    ident=struct.unpack('>I',b[0:4])[0]; mode=struct.unpack('>I',b[0xC:0x10])[0]
    count=struct.unpack('>I',b[0xCC:0xD0])[0]
    if ident>0xFFFF or count>4000 or mode>64: return None
    p=a+0xD0; ops=[]
    for i in range(count):
        cb=rb(p,4)
        if not cb or len(cb)<4: return None
        op=struct.unpack('>I',cb)[0]
        if op>0x6C: return None
        L=oplen(op)
        if L<=0 or not rb(p,L) or len(rb(p,L))<L: return None
        ops.append((p,op,L)); p+=L
    return dict(a=a,id=ident,mode=mode,count=count,size=p-a,ops=ops,end=p)
# find the longest chain
P={}
for o in range(base, base+len(blob)-0xD0, 4):
    r=parse(o)
    if r: P[o]=r
best=None
for o in P:
    n=1; end=P[o]['end']
    while end in P: n+=1; end=P[end]['end']
    if best is None or n>best[0]: best=(n,o,end)
n,o,end=best
print('longest chain: %d containers, 0x%08X..0x%08X' % (n,o,end))
op2=[]
cur=o; ids=[]
while cur in P:
    c=P[cur]; ids.append(c['id'])
    for (p,op,L) in c['ops']:
        if op==2:
            w=[struct.unpack('>I',rb(p+4*k,4))[0] for k in range(L//4)]
            op2.append((cur,c['id'],p,w))
    cur=c['end']
print('containers in chain: %d, id range 0x%X..0x%X' % (len(ids), min(ids), max(ids)))
print('op-2 commands in the chain: %d' % len(op2))
for a,cid,p,w in op2:
    kind=w[2] if len(w)>2 else None; mapw=w[3] if len(w)>3 else None; spawn=w[4] if len(w)>4 else None
    print('  container 0x%08X id=0x%02X  cmd@0x%08X  kind=%s map=%08X spawn=%s  words=%s' % (
        a,cid,p,kind if kind is None else '%d'%kind, mapw if mapw is not None else 0, spawn,' '.join('%08X'%x for x in w)))
import collections
print('kind histogram:', collections.Counter(w[2] for _,_,_,w in op2 if len(w)>2))
print('map-word histogram:', collections.Counter('%08X'%w[3] for _,_,_,w in op2 if len(w)>3))
