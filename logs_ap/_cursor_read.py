import glob, struct
print('%s  %-24s %8s %8s' % ('file', 'when', '+0xE4', '+0xF4'))
for p in sorted(glob.glob(r'build\recomp\atpc_8039CF8C_*_815C16C0.bin')):
    d=open(p,'rb').read()
    if len(d)<0xF8: continue
    e4=struct.unpack('>I', d[0xE4:0xE8])[0]
    f4=struct.unpack('>I', d[0xF4:0xF8])[0]
    e8=struct.unpack('>I', d[0xE8:0xEC])[0]
    print('%-34s %8X %8X   (+0xE8=%08X)' % (p.split('\\')[-1], e4, f4, e8))
print()
print('state object 0x815C16C0: cursor at 0x815C17B4, entries pointer at 0x815C17A8')
