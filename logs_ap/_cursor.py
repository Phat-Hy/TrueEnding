p=r'asm\asm\auto_03_80376B68_text.s'
txt=open(p,encoding='utf-8',errors='replace').read().splitlines()
# find all stores to 0xf4(r15) and to state+0xf4 generally in the 80399148 function
start=None
for i,l in enumerate(txt):
    if l.startswith('.fn fn_80399148,'): start=i; break
n=0
for l in txt[start:start+520]:
    if n>0 and l.startswith('.fn '): break
    n+=1
    if '0xf4(' in l and ('stw' in l or 'lfs' in l or 'stfs' in l):
        print(l.rstrip())
print('---- callers of fn_803ACE18 (the readiness test)')
import re
for i,l in enumerate(txt):
    if 'bl fn_803ACE18' in l or 'bl fn_803ACE1' in l:
        # find enclosing .fn
        j=i
        while j>=0 and not txt[j].startswith('.fn '): j-=1
        print('  call at', l.split('*/')[0].strip(), 'in', txt[j].split(',')[0])
