import struct
D=open(r'build\recomp\memdump_f6000_809A0000_10000.bin','rb').read()
B=0x809A0000
arr=0x809A093C
vals=[struct.unpack('>I',D[arr-B+4*i:arr-B+4*i+4])[0] for i in range(24)]
print('array at 0x809A093C, first 24:'); print(' ', ['%08X'%v for v in vals])
print('array base context 0x809A0920..0x809A0940:', ['%08X'%struct.unpack('>I',D[o-B:o-B+4])[0] for o in range(0x809A0920,0x809A0940,4)])
# count how many entries the array plausibly has (until values leave the pointer ranges)
import collections
print('distinct high bytes:', collections.Counter(v>>24 for v in vals).most_common())
