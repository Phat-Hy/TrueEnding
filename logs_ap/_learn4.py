import struct
PL=open(r'build\recomp\resload_f3654_9226B120.bin','rb').read()
PK=open(r'orig\DATA\files\pack\filesystem.pk','rb')
KH=open(r'orig\DATA\files\pack\filesystem.pkh','rb').read()
def rec(i): return struct.unpack('>4I', KH[4+i*16:4+(i+1)*16])
w=rec(15750); PK.seek(w[1]); d=PK.read(w[3])
size=len(PL); p=4; o=0; toks=0
while o<size:
    flag=d[p]; p+=1
    for k in range(8):
        if o>=size: break
        if (flag>>(7-k))&1==0:
            prod=bytes([d[p]]); p+=1
        else:
            b0,b1=d[p],d[p+1]; p+=2
            n=(b0>>4)+1; disp=((b0&0xF)<<8|b1)+1
            if disp>o:
                print('INVALID token %d out=%d b0=%02x b1=%02x n=%d disp=%d'%(toks,o,b0,b1,n,disp)); raise SystemExit
            prod=bytes(PL[o-disp+j] for j in range(n))
        if prod != PL[o:o+len(prod)]:
            print('DIVERGE token %d out=%d produced=%s expected=%s'%(toks,o,prod.hex(),PL[o:o+len(prod)].hex())); raise SystemExit
        o+=len(prod); toks+=1
print('FULL MATCH: %d bytes, %d tokens, stream %d of %d bytes' % (o,toks,p,len(d)))
