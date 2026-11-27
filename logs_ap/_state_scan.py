import struct
ST=b''.join(open(r'build\recomp\memdump_f6000_%08X_10000.bin'%(0x81640000+i*0x10000),'rb').read() for i in range(2))
SBASE=0x81640000
print('state image', len(ST))
# pointers into the arena
hits={}
for i in range(0,len(ST)-3,4):
    v=struct.unpack('>I',ST[i:i+4])[0]
    if 0x92380000<=v<0x92420000:
        hits.setdefault(v,[]).append(SBASE+i)
print('distinct arena pointers in the state dump:', len(hits))
for v in sorted(hits)[:40]:
    print('  0x%08X  referenced from %s' % (v, ['0x%08X'%a for a in hits[v][:3]]))
print('--- entry table region 0x81642F80..')
for o in range(0x2F80,0x2FC0,16):
    print('  %08X  %s' % (SBASE+o, ' '.join('%08X'%struct.unpack('>I',ST[o+j:o+j+4])[0] for j in range(0,16,4))))
