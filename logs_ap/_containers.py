import struct, sys
sys.path.insert(0,'tools')
from dol_xref import Dol
dol=Dol(); LEN=dol.read(0x8074ED24,512)
def oplen(op): return struct.unpack('>I',LEN[op*4:op*4+4])[0] if op*4+4<=len(LEN) else 0
# contiguous arena 0x92380000..0x92420000 from four 64 KB dumps
ARENA={}
for base in (0x92380000,0x923C0000,0x92400000):
    for i in range(4):
        a=base+i*0x10000
        try: ARENA[a]=open(r'build\recomp\memdump_f6000_%08X_10000.bin'%a,'rb').read()
        except FileNotFoundError: pass
keys=sorted(ARENA); print('arena windows:', ['%08X'%k for k in keys])
def read(a,n):
    for k in keys:
        if k<=a<k+len(ARENA[k]): return ARENA[k][a-k:a-k+n]
    return None
def parse(a):
    b=read(a,0xD0)
    if not b or len(b)<0xD0: return None
    ident,mode=struct.unpack('>I',b[0:4])[0],struct.unpack('>I',b[0xC:0x10])[0]
    count=struct.unpack('>I',b[0xCC:0xD0])[0]
    if ident>0xFFFF or count>4000 or mode>64: return None
    p=a+0xD0; ops=[]; words=[]
    for i in range(count):
        cb=read(p,4)
        if not cb: return None
        op=struct.unpack('>I',cb)[0]
        if op>0x6C: return None
        L=oplen(op)
        if L<=0: return None
        wb=read(p,min(L,32))
        if not wb or len(wb)<4: return None
        ops.append(op); words.append(struct.unpack('>I',wb[:4])[0])
        p+=L
    return dict(id=ident,mode=mode,count=count,ops=ops,size=p-a)
ptrs=[0x923812D0,0x923830B0,0x92388190,0x92389B10,0x9238B490,0x9238D330,0x9238EF70,0x92390910,
      0x92392350,0x92395C50,0x92398B70,0x9239BED0,0x923A05D0,0x923A2A90,0x923A4F10,0x923A6EB0,
      0x923A9070,0x923ABA70,0x923AE5F0,0x923E49F0,0x923E7090,0x923E9970,0x923EBF10,0x923EDDB0,
      0x923EFDD0,0x923F27F0,0x923F52B0,0x923F7A90,0x923FA3F0,0x923FCED0,0x923FEE70,0x92402710,
      0x92405F70,0x9240A7D0,0x9240F3B0,0x92413D50,0x92417250,0x9241B290]
print('%d pointers' % len(ptrs))
found=0; bad=0
for a in ptrs:
    r=parse(a)
    if not r: bad+=1; print('0x%08X  <parse failed>' % a); continue
    has2 = 2 in r['ops']
    if has2: found+=1
    print('0x%08X id=0x%04X mode=%d count=%3d size=0x%5X op2=%s' % (a,r['id'],r['mode'],r['count'],r['size'],'*** YES ***' if has2 else 'no'))
print('parsed %d, failed %d, with op 2: %d' % (len(ptrs)-bad,bad,found))
