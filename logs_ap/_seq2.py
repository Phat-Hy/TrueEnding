p=r'asm\asm\auto_03_80376B68_text.s'
lines=open(p,encoding='utf-8',errors='replace').read().splitlines()
start=None
for i,l in enumerate(lines):
    if l.startswith('.fn fn_80399148,'): start=i; break
body=[]
n=0
for l in lines[start:start+400]:
    if n>0 and l.startswith('.fn '): break
    body.append(l); n+=1
# print the loop region
for i,l in enumerate(body):
    m=l.split('*/')[-1].strip() if '*/' in l else l
    if any(k in m for k in ('803ACE18','0xE4','cmpwi','beq','bne','bl ','b .L')):
        pass
for l in body[110:270]:
    print(l.rstrip())
