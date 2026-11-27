import struct, glob, os, re
targets=[0x81642F90, 0x81643260, 0x816432A0]
for path in sorted(glob.glob(r'build\recomp\memdump_f*.bin')):
    d=open(path,'rb').read()
    m=re.search(r'memdump_f\d+_([0-9A-F]+)_([0-9A-F]+)\.bin$', os.path.basename(path))
    if not m: continue
    base=int(m.group(1),16)
    hits={}
    for t in targets:
        pat=struct.pack('>I',t); s=0
        while True:
            i=d.find(pat,s)
            if i<0: break
            hits.setdefault(t,[]).append(base+i); s=i+1
    # any pointer into the table range
    lo,hi=0x81642F90,0x81643B00
    inrange=[]
    for i in range(0,len(d)-3,4):
        v=struct.unpack('>I',d[i:i+4])[0]
        if lo<=v<hi: inrange.append((base+i,v))
    if hits or inrange:
        print(os.path.basename(path), 'exact:', {hex(k):[hex(x) for x in v[:3]] for k,v in hits.items()},
              'in-range:', [(hex(a),hex(v)) for a,v in inrange[:4]])
