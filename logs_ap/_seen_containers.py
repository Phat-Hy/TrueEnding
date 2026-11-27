"""_seen_containers.py - census of the script containers the field actually dispatches.

Reads a run's [DumpAtPc] pc=0x8039CF8C lines (r4 = the container handed to the scenario command
dispatcher) and reports:

  * how many dispatches were seen and over which frames,
  * the distinct container addresses, with how often each ran,
  * whether any of the map's FOUR command-2 containers (5z 27cn 53) is among them.

Usage: python logs_ap/_seen_containers.py [log]
"""
import collections
import re
import sys

LOG = sys.argv[1] if len(sys.argv) > 1 else 'logs_ap/nav_seen1.log'
OP2 = {0x923CA5E0: 'id 0x17 (entry 10)', 0x923CE610: 'id 0x4F (entry 23)',
       0x923D7388: 'id 0x6F (entry 60)'}

pat = re.compile(r'\[DumpAtPc\] pc=0x8039CF8C frame=(\d+).*?r4=0x([0-9A-Fa-f]{8})')
rows = []
for line in open(LOG, encoding='utf-8', errors='replace'):
    m = pat.search(line)
    if m:
        rows.append((int(m.group(1)), int(m.group(2), 16)))

print('dispatches seen: %d' % len(rows))
if not rows:
    print('NOT ARMED OR NO DISPATCH - no conclusion')
    raise SystemExit(1)
frames = [f for f, _ in rows]
print('frames %d .. %d' % (min(frames), max(frames)))
cnt = collections.Counter(c for _, c in rows)
print('distinct containers: %d' % len(cnt))
for c, n in cnt.most_common(20):
    tag = '   <== COMMAND-2 CONTAINER: %s' % OP2[c] if c in OP2 else ''
    print('  0x%08X  %5d dispatch(es)%s' % (c, n, tag))
hits = [c for c in cnt if c in OP2]
print()
if hits:
    print('RESULT: the field DID dispatch a command-2 container: %s' % ', '.join('0x%08X' % c for c in hits))
else:
    print('RESULT: none of the three command-2 containers was dispatched in this window.')
    print('        (armed: the population above is non-empty, so the probe was live)')
