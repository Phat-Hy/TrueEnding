import struct, mmap
PL=open(r'build\recomp\resload_f3654_9226B120.bin','rb').read()
f=open(r'orig\DATA\files\pack\filesystem.pk','rb')
mm=mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ)
KH=open(r'orig\DATA\files\pack\filesystem.pkh','rb').read()
cnt=struct.unpack('>I',KH[:4])[0]
recs=[struct.unpack('>4I', KH[4+i*16:4+(i+1)*16]) for i in range(cnt)]
import bisect
offs=[r[1] for r in recs]
def which(o):
    i=bisect.bisect_right(offs,o)-1
    if i<0: return None
    if offs[i]<=o<offs[i]+recs[i][3]: return i
    return None
for start in (0x40,0x100,0x200,0x400,0x800,0x1000,0x2000):
    win=PL[start:start+32]
    hits=[]; s=0
    while True:
        i=mm.find(win,s)
        if i<0: break
        hits.append(i); s=i+1
        if len(hits)>6: break
    print('PL[0x%X:0x%X] %s -> %d hit(s) %s' % (start,start+32,win.hex()[:32],len(hits),
          [(hex(h),which(h)) for h in hits[:6]]))
