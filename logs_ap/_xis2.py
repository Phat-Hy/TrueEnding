import sys, struct
sys.path.insert(0,'tools')
from dol_xref import Dol
d=Dol()
want={0x807557C6:'filesystem.pkh',0x80755814:'levels.pkh',0x807557ED:'eventpacks.pkh',0x80755718:'data/map/'}
hits=[]
for base,buf in d.text:
    n=len(buf)//4; regs={}
    for i in range(n):
        w=struct.unpack('>I', buf[i*4:i*4+4])[0]; op=w>>26
        if op==15 and ((w>>16)&31)==0:
            regs[(w>>21)&31]=(i,(w&0xFFFF)<<16)
        elif op in (14,24) and (w>>16)&31 in regs and (w>>21)&31==(w>>16)&31:
            rt=(w>>21)&31; v=(regs[rt][1]+(w&0xFFFF))&0xFFFFFFFF
            if v in want: hits.append((v, base+regs[rt][0]*4, base+i*4))
        elif op in (14,24):
            pass
for v,a,b in hits: print('%s  lis@0x%08X add@0x%08X' % (want[v],a,b))
print('total', len(hits))
