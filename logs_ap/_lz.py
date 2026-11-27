import struct
PK=open(r'orig\DATA\files\pack\filesystem.pk','rb')
KH=open(r'orig\DATA\files\pack\filesystem.pkh','rb').read()
def rec(i): return struct.unpack('>4I', KH[4+i*16:4+(i+1)*16])
def blob(i):
    w=rec(i); PK.seek(w[1]); return PK.read(w[3]), w[2]

def lz(data, size, msb=True, lenbase=3, dispbase=1, revflag=True):
    # revflag: True -> flag bit 0 = literal, 1 = ref
    out=bytearray(); p=4; n=len(data)
    while len(out) < size and p < n:
        flag=data[p]; p+=1
        for k in range(8):
            if len(out) >= size: break
            bit = (flag >> (7-k)) & 1 if msb else (flag >> k) & 1
            if (bit==0) if revflag else (bit==1):
                if p>=n: return bytes(out), 'truncated'
                out.append(data[p]); p+=1
            else:
                if p+1>=n: return bytes(out), 'truncated'
                b0=data[p]; b1=data[p+1]; p+=2
                ln=(b0>>4)+lenbase; disp=((b0&0xF)<<8|b1)+dispbase
                if disp > len(out) or disp<=0: return bytes(out), 'badref'
                for _ in range(ln):
                    out.append(out[len(out)-disp])
                    if len(out)>=size: break
    return bytes(out), 'ok'

recs=[17270,6383,15750,38073,15101,27745,8760,39045]
for r in recs:
    d,sz=blob(r)
    best=None
    for msb in (True,False):
        for rev in (True,False):
            o,st=lz(d,sz,msb=msb,revflag=rev)
            if st=='ok' and len(o)==sz:
                best=(msb,rev,o); break
        if best: break
    print('rec %6d stored=%6d raw=%6d -> %s' % (r,len(d),sz, ('msb=%s revflag=%s'%(best[0],best[1])) if best else 'NO DECODE'))
    if best:
        o=best[2]
        print('   ', o[:72])
