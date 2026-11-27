import re, glob, os, math
trig={'entry10 (405.76,-879.79)':(405.76,-879.79),'entry23 (422.10,-879.58)':(422.10,-879.58),'entry60 (459.67,-504.29)':(459.67,-504.29)}
pat=re.compile(r'\[Nav\] f(\d+) p=\(([-\d.]+),([-\d.]+),([-\d.]+)\)')
best={k:[] for k in trig}; nbad=0; ngood=0
for path in glob.glob(r'logs_ap\nav_*.log'):
    name=os.path.basename(path); mb={k:(1e9,None,None) for k in trig}
    for ln in open(path,encoding='utf-8',errors='replace'):
        m=pat.search(ln)
        if not m: continue
        fr=int(m.group(1)); x=float(m.group(2)); y=float(m.group(3)); z=float(m.group(4))
        if abs(y)>5.0: nbad+=1; continue     # y!=0 -> the void/garbage state, not the field
        ngood+=1
        for k,(tx,tz) in trig.items():
            d=math.hypot(x-tx,z-tz)
            if d<mb[k][0]: mb[k]=(d,fr,(x,z))
    for k,v in mb.items():
        if v[0]<1e9: best[k].append((v[0],name,v[1],v[2]))
print('rows kept %d, dropped (|y|>5) %d' % (ngood,nbad))
for k in trig:
    print('==',k)
    for d,name,fr,p in sorted(best[k])[:5]:
        print('   %7.1f u  %-28s f%-6d at (%s)' % (d,name,fr,p))
