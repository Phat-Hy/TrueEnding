import struct
d=open(r'build\recomp\memdump_f4999_81640000_10000.bin','rb').read()
B=0x81640000
def f(a): return struct.unpack('>f', d[a-B:a-B+4])[0]
# find every occurrence of 405.76 and of -879.79
import math
for target in (405.76, -879.79, 270.81, -799.96):
    hits=[B+i for i in range(0,len(d)-3,4) if abs(f(B+i)-target)<0.01]
    print('%9.2f at %s' % (target,[hex(h) for h in hits[:6]]))
# print a window around the row containing both 405.76 and -879.79
for a in [B+i for i in range(0,len(d)-3,4) if abs(f(B+i)-405.76)<0.01]:
    print('\nwindow around 0x%08X:' % a)
    for k in range(-4,10):
        aa=a+4*k
        v=struct.unpack('>I', d[aa-B:aa-B+4])[0]
        print('   %08X  %08X  %12.4f' % (aa, v, f(aa)))
    break
