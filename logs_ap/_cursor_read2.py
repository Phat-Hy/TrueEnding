import glob, struct
files=sorted(glob.glob(r'build\recomp\atpc_*_815C16C0.bin'))
print('dumps of 0x815C16C0 found:', len(files))
for p in files:
    d=open(p,'rb').read()
    if len(d)<0xF8: continue
    vals={o:struct.unpack('>I', d[o:o+4])[0] for o in (0x60,0x64,0x88,0xE4,0xE8,0xF0,0xF4,0xF8,0xFC)}
    print('%-40s +E4=%08X +E8=%08X +F0=%08X +F4=%08X +F8=%08X +FC=%08X +88=%08X +60=%d' % (
        p.split('\\')[-1], vals[0xE4], vals[0xE8], vals[0xF0], vals[0xF4], vals[0xF8], vals[0xFC], vals[0x88], vals[0x60]))
