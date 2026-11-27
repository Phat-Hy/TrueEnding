# logs_ap/_cursor_dump.py - READ THE SCENARIO STATE AT THE DISPATCHER'S ENTRY (2026-11-28 session 45).
#
# THE BASE IS THE DUMP'S OWN ADDRESS, not a hardcoded object address. cursor4 proved the state object moves
# between runs (0x815C16C0 in 5z 27cn 56's runs, 0x815C16E0 in this session's), so a literal is a trap; the
# file name atpc_<pc>_<n>_<base>.bin carries the base the probe actually used (r3 at the hit).
#
# All offsets are the ones the code uses (5z 27cn 54.5 / 56.2, re-derived here):
#   +0x088 scenarioData pointer      +0x08C scripting-blocked flag   +0x090 command cursor
#   +0x094 CURRENT CONTAINER         +0x09C/+0x0A0 last queue fields +0x0A4 walker slot word
#   +0x0F4 CURSOR (a slot-record pointer)  +0x0FC entry count mirror
#   +0x100 slot-array BASE pointer   +0x104 slot count
#   +0x12C/+0x130 deferred queue
# A 0x140-byte dump contains all of these.
import struct, glob, os, re, sys

log = sys.argv[1] if len(sys.argv) > 1 else r'logs_ap\nav_cursor5.log'
lines = open(log, encoding='utf-8', errors='replace').read().splitlines()
hits = []
for i, ln in enumerate(lines):
    if not ln.startswith('[DumpAtPc] pc='):
        continue
    m = re.search(r'pc=0x([0-9A-Fa-f]+) frame=(\d+) r3=0x([0-9A-Fa-f]+) r4=0x([0-9A-Fa-f]+) '
                  r'r5=0x([0-9A-Fa-f]+) r6=0x([0-9A-Fa-f]+) r7=0x([0-9A-Fa-f]+) '
                  r'r8=0x([0-9A-Fa-f]+) r9=0x([0-9A-Fa-f]+) lr=0x([0-9A-Fa-f]+)', ln)
    wrote = None
    for j in range(i+1, min(i+5, len(lines))):
        mw = re.search(r'wrote (build[/\\]recomp[/\\]atpc_[^\s]+\.bin)', lines[j])
        if mw:
            wrote = mw.group(1)
            break
    if m:
        hits.append(dict(pc=int(m.group(1), 16), frame=int(m.group(2)), r3=int(m.group(3), 16),
                         r4=int(m.group(4), 16), r5=int(m.group(5), 16), r7=int(m.group(7), 16),
                         lr=int(m.group(10), 16), file=wrote))

print('dumps paired: %d' % len(hits))
for k, h in enumerate(hits):
    print('\n=== dump %d: frame=%d lr=0x%08X (call site 0x%08X) r3=0x%08X r4=0x%08X' % (
        k, h['frame'], h['lr'], h['lr'], h['r3'], h['r4']))
    p = (h['file'] or '').replace('\\', os.sep)
    if not p or not os.path.exists(p):
        cands = sorted(glob.glob('build/recomp/atpc_%08X_*_%08X.bin' % (h['pc'], h['r3'])))
        if cands:
            p = cands[min(k, len(cands)-1)]
    if not p or not os.path.exists(p):
        print('  (file missing)')
        continue
    b = open(p, 'rb').read()
    BASE = h['r3']
    def u32(off): return struct.unpack('>I', b[off:off+4])[0]
    def s32(off): return struct.unpack('>i', b[off:off+4])[0]
    print('  file %s (%d bytes, base 0x%08X)' % (p, len(b), BASE))
    print('  +0x088 scenarioData      = 0x%08X' % u32(0x88))
    print('  +0x08C scripting flag    = 0x%08X' % u32(0x8C))
    print('  +0x090 command cursor    = 0x%08X' % u32(0x90))
    print('  +0x094 current container = 0x%08X' % u32(0x94))
    print('  +0x09C / +0x0A0          = 0x%08X / 0x%08X' % (u32(0x9C), u32(0xA0)))
    print('  +0x0A4 walker slot word  = 0x%08X (%d)' % (u32(0xA4), s32(0xA4)))
    cur = u32(0xF4)
    cnt = u32(0xFC)
    sbase = u32(0x100)
    scnt = u32(0x104)
    print('  +0x0F4 CURSOR            = 0x%08X' % cur)
    print('  +0x0FC entry count       = %d' % cnt)
    print('  +0x100 slot-array base   = 0x%08X' % sbase)
    print('  +0x104 slot count        = %d' % scnt)
    print('  +0x12C/+0x130 queue      = 0x%08X / %d' % (u32(0x12C), u32(0x130)))
    print('  +0x0C4..+0x0FF 12-byte records:')
    for off in range(0xC4, 0x100, 12):
        print('    +0x%03X: %08X %08X %08X' % (off, u32(off), u32(off+4), u32(off+8)))
    if cur == 0:
        print('  => CURSOR IS NULL at the dispatcher entry')
    elif sbase and cur >= sbase and (cur - sbase) % 12 == 0 and 0 < (cur - sbase)//12 <= scnt:
        idx = (cur - sbase)//12
        print('  => cursor names slot %d (0x%08X + %d*12)' % (idx, sbase, idx))
    else:
        print('  => cursor 0x%08X is not inside the slot array [0x%08X, +%d)' % (cur, sbase, scnt*12))
