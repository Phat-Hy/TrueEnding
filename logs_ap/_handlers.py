import sys, struct
sys.path.insert(0,'tools')
from dol_xref import Dol
d=Dol()
HAND=0x8074F0B0; STRIDE=12
def handler(op):
    b=d.read(HAND+op*STRIDE+8,4)
    return struct.unpack('>I',b)[0] if len(b)==4 else None
for op in (0x02,0x0B,0x0C,0x09,0x17,0x15,0x06,0x23,0x3A,0x44):
    print('op 0x%02X -> handler 0x%08X' % (op, handler(op)))
# length table too
LEN=0x8074ED24
for op in (0x02,0x0B,0x0C,0x09):
    print('op 0x%02X length %d' % (op, struct.unpack('>I', d.read(LEN+op*4,4))[0]))
