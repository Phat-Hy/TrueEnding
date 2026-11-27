import struct, sys, os
sys.path.insert(0,'tools')
from dol_xref import Dol
dol=Dol()
LEN=dol.read(0x8074ED24,512)
def oplen(op):
    if op*4+4>len(LEN): return 0
    return struct.unpack('>I',LEN[op*4:op*4+4])[0]
BASE=0x923C0000
for fr in (5000,6000,8000):
    img=b''.join(open(r'build\recomp\memdump_f%d_%08X_10000.bin'%(fr,BASE+i*0x10000),'rb').read() for i in range(4))
    print('frame',fr,'merged',len(img),'head',img[:16].hex())
    # find first plausible container
    def parse(o):
        if o+0xD0>len(img)-16: return None
        ident=struct.unpack('>I',img[o:o+4])[0]
        mode=struct.unpack('>I',img[o+0xC:o+0x10])[0]
        count=struct.unpack('>I',img[o+0xCC:o+0xD0])[0]
        if not (1<=count<=4000) or mode>32: return None
        p=o+0xD0; ops=[]
        for i in range(count):
            if p+4>len(img): return None
            op=struct.unpack('>I',img[p:p+4])[0]
            if op>0x6C: return None
            L=oplen(op)
            if L<=0 or p+L>len(img): return None
            ops.append(op); p+=L
        return (ident,mode,count,p-o,ops)
    hits=[]
    for o in range(0,len(img)-0xD0,4):
        r=parse(o)
        if r: hits.append((o,)+r)
    print('  candidate containers:', len(hits))
    for o,ident,mode,count,size,ops in hits[:12]:
        print('   +0x%05X id=%d mode=%d count=%d size=0x%X op2=%s' % (o,ident,mode,count,size,'YES' if 2 in ops else 'no'))
