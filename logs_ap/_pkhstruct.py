import struct
KH=open(r'orig\DATA\files\pack\filesystem.pkh','rb').read()
cnt=struct.unpack('>I',KH[:4])[0]
recs=[struct.unpack('>4I', KH[4+i*16:4+(i+1)*16]) for i in range(cnt)]
d0=[r[0] for r in recs]; d1=[r[1] for r in recs]
inc0=sum(1 for i in range(cnt-1) if d0[i+1]>=d0[i])
inc1=sum(1 for i in range(cnt-1) if d1[i+1]>=d1[i])
print('records', cnt, 'dword0 non-decreasing %d/%d, dword1 %d/%d' % (inc0,cnt-1,inc1,cnt-1))
print('dword0 min/max %08X %08X   dword1 min/max %08X %08X' % (min(d0),max(d0),min(d1),max(d1)))
print('sum raw sizes = %d (0x%X)' % (sum(r[2] for r in recs), sum(r[2] for r in recs)))
print('sum stored     = %d (0x%X)' % (sum(r[3] for r in recs), sum(r[3] for r in recs)))
print('first 4 recs', [tuple('%08X'%x for x in r) for r in recs[:4]])
# does dword0 sequence look like cumulative raw sizes?
cum=0; ok=0
for i,r in enumerate(recs[:500]):
    if r[0]==cum: ok+=1
    cum+=r[2]
print('records whose dword0 == cumulative raw size (first 500):', ok)
