import struct, itertools
PK=open(r'orig\DATA\files\pack\filesystem.pk','rb')
KH=open(r'orig\DATA\files\pack\filesystem.pkh','rb').read()
def rec(i): return struct.unpack('>4I', KH[4+i*16:4+(i+1)*16])
def blob(i):
    w=rec(i); PK.seek(w[1]); return PK.read(w[3]), w[2]

def dec(data, size, msb, lit0, lenhi, lenbase, dispbase, ext, zerowin):
    out=bytearray(); p=4; n=len(data)
    while len(out)<size:
        if p>=n: return None
        flag=data[p]; p+=1
        for k in range(8):
            if len(out)>=size: break
            bit=(flag>>(7-k))&1 if msb else (flag>>k)&1
            islit=(bit==0) if lit0 else (bit==1)
            if islit:
                if p>=n: return None
                out.append(data[p]); p+=1
            else:
                if p+1>=n: return None
                b0=data[p]; b1=data[p+1]; p+=2
                nib = (b0>>4) if lenhi else (b0&0xF)
                rest= (b0&0xF) if lenhi else (b0>>4)
                ln=nib+lenbase; disp=(rest<<8|b1)+dispbase
                if ext=='A' and nib==0xF:
                    if p>=n: return None
                    ln += data[p]; p+=1
                if disp<=0: return None
                for _ in range(ln):
                    src=len(out)-disp
                    if src<0:
                        if not zerowin: return None
                        out.append(0)
                    else: out.append(out[src])
                    if len(out)>=size: break
    return bytes(out) if len(out)==size else None

tests=[(17270,65600),(15750,32832),(8760,16448),(15101,8256),(6383,1620),(38073,668),(27745,94),(39045,1620)]
for msb,lit0,lenhi,lb,db,ext,zw in itertools.product((True,False),(True,False),(True,False),(2,3),(0,1),('none','A'),(True,False)):
    ok=True
    for r,sz in tests:
        d,_=blob(r)
        if dec(d,sz,msb,lit0,lenhi,lb,db,ext,zw) is None:
            ok=False; break
    if ok:
        print('HIT msb=%s lit0=%s lenhi=%s base=%d disp+%d ext=%s zerowin=%s' % (msb,lit0,lenhi,lb,db,ext,zw))
