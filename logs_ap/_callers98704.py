p=r'asm\asm\auto_03_80376B68_text.s'
txt=open(p,encoding='utf-8',errors='replace').read().splitlines()
for i,l in enumerate(txt):
    if l.startswith('.fn fn_80398704,'):
        start=i; break
n=0
for l in txt[start:start+26]:
    if n>0 and l.startswith('.fn '): break
    print(l.split('*/')[-1].strip()); n+=1
print('--- callers of fn_80398704')
for i,l in enumerate(txt):
    if 'bl fn_80398704' in l:
        j=i
        while j>=0 and not txt[j].startswith('.fn '): j-=1
        print('  in', txt[j].split(',')[0], 'at', l.split('*/')[0].strip())
        for k in range(max(0,i-6), i+1):
            print('      ', txt[k].split('*/')[-1].strip())
