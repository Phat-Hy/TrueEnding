import struct, math, sys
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
    p=a+0xD0
    for i in range(count):
        cb=rb(p,4)
        if not cb or len(cb)<4: return None
        op=struct.unpack('>I',cb)[0]
        if op>0x6C: return None
        L=oplen(op)
        if L<=0 or not rb(p,L) or len(rb(p,L))<L: return None
        p+=L
    return dict(a=a,id=ident,count=count,end=p)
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
chain={}; cur=o
while cur in P:
    c=P[cur]; chain.setdefault(c['id'],[]).append(c['a']); cur=c['end']
print('chain containers %d, distinct ids %d, id range 0x%X..0x%X' % (n,len(chain),min(chain),max(chain)))
dups={k:v for k,v in chain.items() if len(v)>1}
print('duplicate ids:', dups if dups else 'none')
# entries
ST=b''.join(open(r'build\recomp\memdump_f6000_%08X_10000.bin'%(0x81640000+i*0x10000),'rb').read() for i in range(2))
SB=0x81640000; ents=0x81642F90
D=open(r'build\recomp\memdump_f6000_809A0000_10000.bin','rb').read()
def arr(i): return struct.unpack('>I',D[0x809A093C-0x809A0000+4*i:0x809A093C-0x809A0000+4*i+4])[0]
def eu(a): return struct.unpack('>I',ST[a-SB:a-SB+4])[0]
def ef(a): return struct.unpack('>f',ST[a-SB:a-SB+4])[0]
bad=0; missing=0
for i in range(140):
    sid=arr(i); o2=ents+i*0x48
    ptr=eu(o2+0x28)
    if ptr != 0x809A093C+4*i: bad+=1
    if sid not in chain: missing+=1
print('entries 0..139: +0x28 walk mismatches %d, ids not in chain %d' % (bad,missing))
print('all 140 ids: %s' % [arr(i) for i in range(140)][:40])
pts={9:(270.81,-799.96),22:(729.05,-370.57),57:(373.57,-218.60),118:(31.88,265.44)}
known={'field start (3.6,21.1)':(3.6,21.1),'drive6 pocket (136.2,-564.5)':(136.2,-564.5),
       'rail crossing end (274.9,-696.8)':(274.9,-696.8),'story park (9.8,-248.0)':(9.8,-248.0)}
for i,(x,z) in pts.items():
    sid=arr(i); o2=ents+i*0x48
    print('entry %3d (id %3d) -> script 0x%02X at container(s) %s  trigger (%.2f,%.2f) r=%s' % (
        i,eu(o2),sid,['0x%08X'%a for a in chain.get(sid,[])],x,z,'%.2f'%ef(o2+0x20)))
    for k,(kx,kz) in known.items():
        print('        distance to %-32s %7.1f u' % (k, math.hypot(x-kx,z-kz)))
