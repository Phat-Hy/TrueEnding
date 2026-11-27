import struct
PL=open(r'build\recomp\resload_f3654_9226B120.bin','rb').read()
PK=open(r'orig\DATA\files\pack\filesystem.pk','rb')
KH=open(r'orig\DATA\files\pack\filesystem.pkh','rb').read()
def rec(i): return struct.unpack('>4I', KH[4+i*16:4+(i+1)*16])
w=rec(15750); PK.seek(w[1]); d=PK.read(w[3])
size=len(PL); p=4; o=0; toks=0; log=[]
while o<size and p<len(d):
    flag=d[p]; p+=1
    for k in range(8):
        if o>=size: break
        if (flag>>(7-k))&1==0:
            prod=bytes([d[p]]); p+=1; kind='LIT'
        else:
            b0,b1=d[p],d[p+1]; p+=2
            n=(b0>>4)+3; disp=((b0&0xF)<<8|b1)+1; kind='REF'
            if disp>o:
                print('FIRST INVALID at token %d out=%d: b0=%02x b1=%02x len=%d disp=%d' % (toks,o,b0,b1,n,disp))
                for x in log[-8:]: print('   ',x)
                raise SystemExit
            prod=bytes(PL[o-disp+j] for j in range(n))
        if prod != PL[o:o+len(prod)]:
            print('FIRST DIVERGENCE at token %d out=%d (%s)' % (toks,o,kind))
            print('  produced:', prod.hex(), prod)
            print('  expected:', PL[o:o+len(prod)].hex(), PL[o:o+len(prod)])
            for x in log[-8:]: print('   ',x)
            print('  stream:', d[p-24:p+8].hex())
            raise SystemExit
        log.append('%4d out=%5d %s n=%2d %s' % (toks,o,kind,len(prod), ('b0=%02x b1=%02x'%(b0,b1)) if kind=='REF' else ('b=%02x'%prod[0])))
        o+=len(prod); toks+=1
print('FULL MATCH to', o, 'of', size)
