p=r'asm\asm\auto_03_80376B68_text.s'
txt=open(p,encoding='utf-8',errors='replace').read().splitlines()
cur=None
hits=[]
for i,l in enumerate(txt):
    if l.startswith('.fn '):
        cur=l.split(',')[0][4:]
    if ' 0xf4(' in l and ('stw' in l):
        # only stores whose base register could be the scenario state: fn must be in 0x8039xxxx
        if cur.startswith('fn_8039') or cur.startswith('fn_803A') or cur.startswith('fn_8038'):
            hits.append((cur, l.split('*/')[-1].strip(), l.split('/*')[1].split('*/')[0].strip() if '/*' in l else ''))
print('stores to +0xF4 in the scenario module:', len(hits))
for fn,ins,addr in hits[:30]:
    print('  %-14s %-30s %s' % (fn, ins, addr))
