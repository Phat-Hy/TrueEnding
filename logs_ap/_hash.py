import struct, zlib
KH=open(r'orig\DATA\files\pack\filesystem.pkh','rb').read()
cnt=struct.unpack('>I',KH[:4])[0]
recs=[struct.unpack('>4I', KH[4+i*16:4+(i+1)*16]) for i in range(cnt)]
cands=[(i,r) for i,r in enumerate(recs) if r[2]==0x8040]
print('candidates', len(cands))
names=['data/texture/tt001_10_ch02.texture','/data/texture/tt001_10_ch02.texture',
       'data/texture/tt001_10_ch02.texture\0','tt001_10_ch02.texture','DATA/TEXTURE/TT001_10_CH02.TEXTURE']
def djb2(s):
    h=5381
    for c in s: h=((h*33)+c)&0xFFFFFFFF
    return h
def djb2x(s):
    h=5381
    for c in s: h=((h*33)^c)&0xFFFFFFFF
    return h
def fnv1a(s):
    h=2166136261
    for c in s: h=((h^c)*16777619)&0xFFFFFFFF
    return h
def sdbm(s):
    h=0
    for c in s: h=(c+(h<<6)+(h<<16)-h)&0xFFFFFFFF
    return h
def pjw(s):
    h=0
    for c in s:
        h=((h<<4)+c)&0xFFFFFFFF
        g=h&0xF0000000
        if g: h^=g>>24; h^=g
    return h&0xFFFFFFFF
def crc(s): return zlib.crc32(s)&0xFFFFFFFF
fns={'djb2':djb2,'djb2x':djb2x,'fnv1a':fnv1a,'sdbm':sdbm,'pjw':pjw,'crc32':crc}
for n in names:
    b=n.encode()
    for fn,f in fns.items():
        v=f(b)
        hits=[i for i,r in cands if r[0]==v]
        if hits: print('HIT', n, fn, hex(v), hits[:4])
print('sample candidate dwords:', ['%08X'%r[0] for i,r in cands[:6]])
