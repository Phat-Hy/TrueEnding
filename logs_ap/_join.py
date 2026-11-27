import struct
ST=b''.join(open(r'build\recomp\memdump_f6000_%08X_10000.bin'%(0x81640000+i*0x10000),'rb').read() for i in range(2))
SB=0x81640000; ents=0x81642F90
D=open(r'build\recomp\memdump_f6000_809A0000_10000.bin','rb').read()
AB=0x809A0000
def arr(i): return struct.unpack('>I',D[0x809A093C-AB+4*i:0x809A093C-AB+4*i+4])[0]
def eu(a): return struct.unpack('>I',ST[a-SB:a-SB+4])[0]
def ef(a): return struct.unpack('>f',ST[a-SB:a-SB+4])[0]
ids=[arr(i) for i in range(200)]
print('entry array first 60 ids:', ids[:60])
targets={0xB:'0x0B',0x17:'0x17',0x4F:'0x4F',0x6F:'0x6F',0xDD:'0xDD',0xDE:'0xDE'}
print()
print('%3s %4s %4s %8s %8s %8s %7s %7s %7s %7s' % ('idx','eid','sid','x','y','z','a','b','r','?24'))
for i in range(160):
    sid=arr(i)
    if sid in targets:
        o=ents+i*0x48
        print('%3d %4d %4s %8.2f %8.2f %8.2f %7.2f %7.2f %7.2f %7.2f' % (
            i, eu(o), targets[sid], ef(o+4),ef(o+8),ef(o+0xC),ef(o+0x18),ef(o+0x1C),ef(o+0x20),ef(o+0x14)))
