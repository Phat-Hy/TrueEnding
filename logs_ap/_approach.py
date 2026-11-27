import re, glob, math, os
trig={'entry10 script 0x17':(405.76,-879.79),'entry23 script 0x4F':(422.10,-879.58),'entry60 script 0x6F':(459.67,-504.29)}
best={k:(1e9,None,None) for k in trig}
pat=re.compile(r'\[Nav\] f(\d+) p=\(([-\d.]+),([-\d.]+),([-\d.]+)\)')
n=0
for path in glob.glob(r'logs_ap\nav_*.log'):
    try: lines=open(path,encoding='utf-8',errors='replace').read().splitlines()
    except OSError: continue
    for ln in lines:
        m=pat.search(ln)
        if not m: continue
        n+=1
        fr=int(m.group(1)); x=float(m.group(2)); z=float(m.group(4))
        for k,(tx,tz) in trig.items():
            d=math.hypot(x-tx,z-tz)
            if d<best[k][0]: best[k]=(d,os.path.basename(path),fr,(x,z))
print('nav position rows scanned:', n)
for k,(d,f,fr,p) in best.items():
    print('%-22s closest %8.1f u  %s f%d  at (%s)' % (k,d,f,fr,p))
