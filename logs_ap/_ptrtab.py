import sys, struct
sys.path.insert(0,'tools')
from dol_xref import Dol
d=Dol()
found=[]
for base,buf in d.data:
    for i in range(0,len(buf)-3,4):
        v=struct.unpack('>I',buf[i:i+4])[0]
        if 0x80755000<=v<0x80756000:
            s=d.string_at(v,60)
            found.append((base+i, v, s))
print('pointer table entries into 0x80755xxx:', len(found))
for a,v,s in found[:30]:
    print('0x%08X -> 0x%08X %r' % (a,v,s))
