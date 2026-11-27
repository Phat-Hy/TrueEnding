import re
d=open(r'orig\DATA\files\LastWorld_tools.rso','rb').read()
print('size',len(d), d[:8].hex())
for pat in (b'chnk', b'wii ', b'filesystem.pkh', b'pack/', b'data/texture/'):
    print(pat, d.find(pat))
strs=[m.group() for m in re.finditer(rb'[ -~]{8,}', d)]
print('strings', len(strs), strs[:12])
