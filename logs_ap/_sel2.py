import re
d=open(r'orig\DATA\files\LastWorld.sel','rb').read()
print('size',len(d))
for pat in (b'chnk', b'wii ', b'filesystem', b'pack/'):
    print(pat, d.find(pat))
print([m.group() for m in re.finditer(rb'[ -~]{6,}', d)][:20])
