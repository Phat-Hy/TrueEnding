"""Drop every manifest row that never dispatched in a gate run (AP-DA §2, AP-DB).

The ledger ([NativeLedger], TLS_NATIVE_LEDGER=1) lists every row the probe saw; a row that is not in
it ran zero times in the run, so it is unproven - it emitted cleanly and compiled, but nothing about
its body was checked. The bodies stay in port/native/ (re-adding a row is one line).

    python tools/port_prune_rows.py logs_ap/gate_batch17.log.a1 [--dry]
"""
import re, sys, pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
LOG = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else None
DRY = '--dry' in sys.argv
if LOG is None or not LOG.exists():
    print('usage: python tools/port_prune_rows.py <gate log> [--dry]')
    sys.exit(2)

led = set()
for line in LOG.read_text(encoding='utf-8', errors='replace').splitlines():
    m = re.search(r'\[NativeLedger\]\s+0x([0-9A-F]{8})', line)
    if m:
        led.add(int(m.group(1), 16))
print('ledger: %d row(s) dispatched' % len(led))

man = ROOT / 'port' / 'native' / 'manifest.tsv'
lines = man.read_text(encoding='utf-8', errors='replace').splitlines()
rows = []
for line in lines:
    s = line.split('#', 1)[0].strip()
    if s and re.match(r'^0x[0-9A-Fa-f]{8}\s', s):
        rows.append(int(s.split()[0], 16))
print('manifest: %d row(s), %d dispatched, %d never dispatched'
      % (len(rows), len([p for p in rows if p in led]), len([p for p in rows if p not in led])))

drop = set(p for p in rows if p not in led)
if drop:
    print('never dispatched:')
    for p in sorted(drop):
        print('  0x%08X' % p)
if DRY:
    sys.exit(0)

kept = []
for line in lines:
    s = line.split('#', 1)[0].strip()
    if s and re.match(r'^0x[0-9A-Fa-f]{8}\s', s):
        if int(s.split()[0], 16) in drop:
            continue
    kept.append(line)
man.write_text('\n'.join(kept) + '\n', encoding='utf-8', newline='\n')

# Prune the bodies of functions that now have no row at all (AP-CO §2b): an object with no row is
# compiled and linked and never dispatched, which is dead weight in the manifest's own terms.
for c in sorted((ROOT / 'port' / 'native').glob('fn_*.c')):
    body = c.read_text(encoding='utf-8', errors='replace')
    pcs = [int(m.group(1), 16) for m in re.finditer(r'^// PORT-ROW: 0x([0-9A-F]{8})', body, re.M)]
    if pcs and not any(p not in drop for p in pcs):
        print('  body with no surviving row: %s (kept on disk; remove by hand if unwanted)' % c.name)

remain = [int(l.split('#', 1)[0].strip().split()[0], 16) for l in kept
          if l.split('#', 1)[0].strip() and re.match(r'^0x[0-9A-Fa-f]{8}\s', l.split('#', 1)[0].strip())]
print('removed %d row(s); manifest now %d row(s)' % (len(drop), len(remain)))
