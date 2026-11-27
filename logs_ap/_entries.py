import struct
ST=b''.join(open(r'build\recomp\memdump_f6000_%08X_10000.bin'%(0x81640000+i*0x10000),'rb').read() for i in range(2))
SB=0x81640000; base=0x81642F90
def u(o): return struct.unpack('>I',ST[o-SB:o-SB+4])[0]
def f(o): return struct.unpack('>f',ST[o-SB:o-SB+4])[0]
STRIDE=0x48
print('%3s %8s %-46s %10s %6s' % ('idx','id','floats +04,+08,+0C,+10,+14,+18,+1C,+20,+24','ptr+28','slot'))
for i in range(24):
    o=base+i*STRIDE
    eid=u(o); fl=[f(o+4+4*k) for k in range(9)]; ptr=u(o+0x28); slot=u(o+0x2C)
    print('%3d %8d %s %08X %6d' % (i,eid,' '.join('%8.2f'%v for v in fl),ptr,slot if slot<2**31 else slot-2**32))
