import re, glob, os
pat=re.compile(r'\[Nav\] f(\d+) p=\(([-\d.]+),([-\d.]+),([-\d.]+)\)')
xs=[]; zs=[]; n=0; per={}
for path in glob.glob(r'logs_ap\nav_*.log'):
    for ln in open(path,encoding='utf-8',errors='replace'):
        m=pat.search(ln)
        if not m: continue
        x=float(m.group(2)); z=float(m.group(4)); n+=1
        xs.append(x); zs.append(z)
        per.setdefault(os.path.basename(path),[]).append((x,z))
print('rows',n,'x range %.1f..%.1f  z range %.1f..%.1f' % (min(xs),max(xs),min(zs),max(zs)))
# deepest south point per log, and how many logs ever pass z < -700 / -800
deep=sorted(((min(z for x,z in v),k) for k,v in per.items() if v))[:6]
print('deepest south reaches:', [(round(d,1),k) for d,k in deep])
print('logs reaching z<-700:', sum(1 for v in per.values() if v and min(z for x,z in v)<-700))
print('logs reaching z<-800:', sum(1 for v in per.values() if v and min(z for x,z in v)<-800))
print('logs reaching x>380:', sum(1 for v in per.values() if v and max(x for x,z in v)>380))
