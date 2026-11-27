import struct, sys
sys.path.insert(0,'tools')
from dol_xref import Dol
dol=Dol(); LEN=dol.read(0x8074ED24,512)
def oplen(op):
    return struct.unpack('>I',LEN[op*4:op*4+4])[0] if op*4+4<=len(LEN) else 0
BASE=0x923C0000
img=b''.join(open(r'build\recomp\memdump_f6000_%08X_10000.bin'%(BASE+i*0x10000),'rb').read() for i in range(4))
def parse(o):
    if o<0 or o+0xD0>len(img)-8: return None
    ident=struct.unpack('>I',img[o:o+4])[0]
    mode=struct.unpack('>I',img[o+0xC:o+0x10])[0]
    count=struct.unpack('>I',img[o+0xCC:o+0xD0])[0]
    if ident>0xFFFF or not (0<=count<=4000) or mode>64: return None
    p=o+0xD0; ops=[]
    for i in range(count):
        if p+4>len(img): return None
        op=struct.unpack('>I',img[p:p+4])[0]
        if op>0x6C: return None
        L=oplen(op)
        if L<=0 or p+L>len(img): return None
        ops.append(op); p+=L
    return dict(o=o,ident=ident,mode=mode,count=count,size=p-o,ops=ops,end=p)
a=parse(0x22410)
assert a and a['ident']==0xD5, a
chain=[a]; cur=a
while cur['end']<len(img)-0xD0:
    nxt=parse(cur['end'])
    if not nxt: break
    chain.append(nxt); cur=nxt
cur=a; back=[]
while cur['o']>0:
    found=None
    for o in range(max(0,cur['o']-0x4000), cur['o'], 4):
        r=parse(o)
        if r and r['end']==cur['o'] and (found is None or o>found['o']): found=r
    if not found: break
    back.append(found); cur=found
allc=list(reversed(back))+chain
print('chained: %d containers, +0x%05X..+0x%05X (0x%08X..0x%08X)' % (len(allc), allc[0]['o'], allc[-1]['end'], BASE+allc[0]['o'], BASE+allc[-1]['end']))
print('ids: %s' % ' '.join('%X'%c['ident'] for c in allc[:40]))
op2=[c for c in allc if 2 in c['ops']]
print('containers containing op 2: %d' % len(op2))
for c in op2:
    print('  +0x%05X 0x%08X id=0x%02X mode=%d count=%d size=0x%X ops=%s' % (c['o'],BASE+c['o'],c['ident'],c['mode'],c['count'],c['size'],','.join('%02X'%x for x in c['ops'])))
import collections
print('opcode histogram over all chained containers:', collections.Counter(o for c in allc for o in c['ops']).most_common(12))
