import re, glob, os, math
trig={'entry10 (405.76,-879.79)':(405.76,-879.79),'entry23 (422.10,-879.58)':(422.10,-879.58),'entry60 (459.67,-504.29)':(459.67,-504.29)}
pat=re.compile(r'\[Nav\] f(\d+) p=\(([-\d.]+),([-\d.]+),([-\d.]+)\)')
void={'nav_relstraight12.log'}
best={k:[] for k in trig}
for path in glob.glob(r'logs_ap\nav_*.log'):
    name=os.path.basename(path)
    mbest={k:(1e9,None,None) for k in trig}
    for ln in open(path,encoding='utf-8',errors='replace'):
        m=pat.search(ln)
        if not m: continue
        fr=int(m.group(1)); x=float(m.group(2)); z=float(m.group(4))
        for k,(tx,tz) in trig.items():
            d=math.hypot(x-tx,z-tz)
            if d<mbest[k][0]: mbest[k]=(d,fr,(x,z))
    for k,(d,fr,p) in mbest.items():
        if d<1e9: best[k].append((d,name,fr,p))
for k in trig:
    print('==', k)
    for d,name,fr,p in sorted(best[k])[:6]:
        print('   %7.1f u  %-28s f%-6d at (%s)%s' % (d,name,fr,p,'  [VOID]' if name in void else ''))
