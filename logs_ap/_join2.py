import struct, sys, collections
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
best=max(((sum(1 for _ in iter(int,1)),0) for _ in []), default=(0,0))
n0,o0,end0=0,0,0
for o in P:
    n=1; end=P[o]['end']
    while end in P: n+=1; end=P[end]['end']
    if n>n0: n0,o0,end0=n,o,end
chain={}; cur=o0
while cur in P:
    c=P[cur]; chain.setdefault(c['id'],[]).append(c['a']); cur=c['end']
ST=b''.join(open(r'build\recomp\memdump_f6000_%08X_10000.bin'%(0x81640000+i*0x10000),'rb').read() for i in range(2))
SB=0x81640000; ents=0x81642F90
D=open(r'build\recomp\memdump_f6000_809A0000_10000.bin','rb').read(); DB=0x809A0000
def u32(a):
    if SB<=a<SB+len(ST): return struct.unpack('>I',ST[a-SB:a-SB+4])[0]
    if DB<=a<DB+len(D): return struct.unpack('>I',D[a-DB:a-DB+4])[0]
    return None
def f32(a):
    if SB<=a<SB+len(ST): return struct.unpack('>f',ST[a-SB:a-SB+4])[0]
    return None
print('chain: %d containers, %d distinct ids (0x%X..0x%X)' % (n0,len(chain),min(chain),max(chain)))
# per entry: pointer at +0x28 -> u32 value
rows=[]
for i in range(140):
    o=ents+i*0x48
    ptr=u32(o+0x28)
    sid=u32(ptr) if ptr else None
    rows.append((i,u32(o),ptr,sid,f32(o+4),f32(o+0xC)))
print('ptr in 0x809xxxxx: %d/140; sid in chain: %d/140' % (
    sum(1 for r in rows if r[2] and 0x80900000<=r[2]<0x80A00000),
    sum(1 for r in rows if r[3] in chain)))
op2ids={0x17,0x4F,0x6F,0xDD}
print()
for i,eid,ptr,sid,x,z in rows:
    if sid in op2ids:
        print('entry %3d (id %3d) ptr=0x%08X script=0x%02X container=%s trigger=(%.2f, %.2f)' % (
            i,eid,ptr,sid,['0x%08X'%a for a in chain.get(sid,['none'])],x,z))
print()
print('entries whose script id is a chain id but NOT an op-2 container: e.g.',
      [(r[0],'0x%02X'%r[3]) for r in rows[:8] if r[3] in chain][:8])
