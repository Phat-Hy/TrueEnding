import struct
pf=open(r'orig\DATA\files\pack\filesystem.pfs','rb').read()
pk=open(r'orig\DATA\files\pack\filesystem.pkh','rb').read()
cnt=struct.unpack('>I',pk[:4])[0]
def rec(i):
    b=pk[4+i*16:4+(i+1)*16]
    return struct.unpack('>4I',b)
reads=[(17270,623346176,15008),(6383,450553312,1280),(15750,624213216,7712),(38073,450656832,448),
       (15101,623967936,736),(27745,450699296,96),(8760,623313536,3904),(39045,450669440,1088)]
print('%6s %-52s %10s %10s %10s %10s' % ('rec','4 dwords','off','len','w2','w3'))
for r,off,ln in reads:
    w=rec(r)
    print('%6d %-52s %10d %10d %10d %10d' % (r, ' '.join('%08X'%x for x in w), w[1], ln, w[2], w[3]))
print()
print('count', cnt)
