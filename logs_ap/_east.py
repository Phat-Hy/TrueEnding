import re, glob, os
pat=re.compile(r'\[Nav\] f(\d+) p=\(([-\d.]+),([-\d.]+),([-\d.]+)\)')
rows=[]
for path in glob.glob(r'logs_ap\nav_*.log'):
    name=os.path.basename(path); best=None
    for ln in open(path,encoding='utf-8',errors='replace'):
        m=pat.search(ln)
        if not m: continue
        fr=int(m.group(1)); x=float(m.group(2)); z=float(m.group(4))
        if x>380 and (best is None or x>best[1]): best=(fr,x,z)
    if best: rows.append((best[1],name,best[0],best[2]))
for x,name,fr,z in sorted(rows, reverse=True):
    print('max x %7.1f  %-30s f%-6d  z=%7.1f  dist to box=(%.0f)' % (x,name,fr,z, ((x-459.67)**2+(z+504.29)**2)**0.5))
