import glob, struct
for p in sorted(glob.glob(r'build\recomp\atpc_8039CF8C_*_815C16C0.bin'))[:1]:
    d=open(p,'rb').read(); print(p, len(d))
    for off in range(0, min(len(d),0x100), 16):
        w=[struct.unpack('>I', d[off+i:off+i+4])[0] for i in range(0,16,4)]
        f=[struct.unpack('>f', struct.pack('>I',x))[0] for x in w]
        print('  +0x%02X  %s   f: %s' % (off, ' '.join('%08X'%x for x in w),
              ' '.join('%10.3f'%v for v in f)))
