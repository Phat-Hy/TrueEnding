import re
p=r'asm\asm\auto_03_80376B68_text.s'
txt=open(p,encoding='utf-8',errors='replace').read().splitlines()
calls=[]
for i,l in enumerate(txt):
    if 'bl fn_80399148' in l:
        j=i
        while j>=0 and not txt[j].startswith('.fn '): j-=1
        calls.append((i, txt[j].split(',')[0], l.split('*/')[0].strip()))
for i,fn,ln in calls:
    print('caller %s   at %s' % (fn, ln))
    for k in range(max(0,i-8), i+1):
        print('     ', txt[k].split('*/')[-1].strip())
