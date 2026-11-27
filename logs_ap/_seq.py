import re
p=r'G:\Program\Project The Maybe(Not) Last Story\asm\asm\auto_03_80376B68_text.s'
lines=open(p,encoding='utf-8',errors='replace').read().splitlines()
for i,l in enumerate(lines):
    if l.startswith('.fn fn_80399148,'): start=i; break
n=0
for l in lines[start:start+150]:
    if n>0 and l.startswith('.fn '): break
    print(l.rstrip()); n+=1
