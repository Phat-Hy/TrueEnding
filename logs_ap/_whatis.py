import struct
d=open(r'build\recomp\memdump_f6000_92380000_10000.bin','rb').read()
for a in (0x923812D0,0x923830B0,0x92392350):
    o=a-0x92380000
    print('0x%08X:' % a)
    for j in range(0,0x40,16):
        print('   %s  %s' % (' '.join('%02x'%c for c in d[o+j:o+j+16]), ''.join(chr(c) if 32<=c<127 else '.' for c in d[o+j:o+j+16])))
ST=b''.join(open(r'build\recomp\memdump_f6000_%08X_10000.bin'%(0x81640000+i*0x10000),'rb').read() for i in range(2))
SB=0x81640000
for a in (0x816514A0,0x81651494,0x81651470):
    o=a-SB
    print('slot table at 0x%08X: %s' % (a, ' '.join('%08X'%struct.unpack('>I',ST[o+j*4:o+j*4+4])[0] for j in range(6))))
