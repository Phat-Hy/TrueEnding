import struct
ST=b''.join(open(r'build\recomp\memdump_f6000_%08X_10000.bin'%(0x81640000+i*0x10000),'rb').read() for i in range(2))
SB=0x81640000; ents=0x81642F90
def u(a): return struct.unpack('>I',ST[a-SB:a-SB+4])[0]
def f(a): return struct.unpack('>f',ST[a-SB:a-SB+4])[0]
for i in (10,23,60):
    o=ents+i*0x48
    print('entry %2d (eid %d) floats +04..+24: %s' % (i,u(o),' '.join('%8.2f'%f(o+4+4*k) for k in range(9))))
    print('            ptr+28=0x%08X slot+2C=%d' % (u(o+0x28), u(o+0x2C)))
