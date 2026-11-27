import struct
pk=open(r'orig\DATA\files\pack\filesystem.pkh','rb').read()
offs=[623346176,450553312,624213216,450656832,623967936,450699296,623313536,450669440]
recs=(len(pk)-4)//16
for v in offs:
    pat=struct.pack('>I',v)
    hits=[i for i in range(0,len(pk)-4) if pk[i:i+4]==pat]
    # record index and field index
    info=[]
    for h in hits[:4]:
        rel=h-4
        info.append('rec %d field %d (rec-off %d)' % (rel//16, (rel%16)//4, rel%16))
    print('%d 0x%08X hits=%d %s' % (v,v,len(hits),info))
