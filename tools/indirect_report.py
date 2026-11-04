"""5c.46 AP-DB: the analysis half of the indirect-class measurement.

Reads the `[NativeIndirect]` lines a runner run wrote (TLS_NATIVE_INDIRECT=build/indirect_heads.txt)
and answers the brief's item 3:

  * per indirect SITE: how many distinct targets the gate's content takes, and how often;
  * what each target resolves to (a named function, an unnamed function, or a pc that is not a
    function entry at all);
  * whether the target is already covered by a manifest row (the row set, or a row inside the
    function that contains it).

    python tools/indirect_report.py logs_ap/gate_batchNN.log.a1 [top]
"""
import re, sys, pathlib, collections, bisect

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

LOG = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else None
TOPN = int(sys.argv[2]) if len(sys.argv) > 2 else 25
if LOG is None or not LOG.exists():
    print('usage: python tools/indirect_report.py <log> [top]')
    sys.exit(2)

PAIR = re.compile(r'^\[NativeIndirect\]\s+site ([0-9A-F]{8}) -> ([0-9A-F]{8})\s+(\d+) call\(s\)')
SUM = re.compile(r'^\[NativeIndirect\]\s+(\d+) indirect call\(s\) over (\d+) \(site,target\) pair\(s\)'
                 r'.*?(\d+) site\(s\) in the table')

pairs = []          # (site, target, n)
summary = None
for line in LOG.read_text(encoding='utf-8', errors='replace').splitlines():
    m = PAIR.match(line)
    if m:
        pairs.append((int(m.group(1), 16), int(m.group(2), 16), int(m.group(3))))
        continue
    m = SUM.match(line)
    if m:
        summary = tuple(int(m.group(i)) for i in (1, 2, 3))

if not pairs:
    print('no [NativeIndirect] lines in %s (was TLS_NATIVE_INDIRECT set?)' % LOG.name)
    sys.exit(1)

# THE ONE FALSE POSITIVE, and why the filter is exact. The instrument fires on "the chunk wrote a
# table continuation into lr", which is what a `bctrl` does - but a CALLEE's epilogue also restores
# lr to its caller's continuation and then returns through it, so that `blr` records
# (continuation -> continuation). A genuine indirect exit always has pc != lr; a `blr` always has
# pc == lr. So `target == site` is not an indirect call, it is a return, and it is dropped here.
raw_pairs, raw_calls = len(pairs), sum(n for _, _, n in pairs)
returning = [(s, t, n) for s, t, n in pairs if s == t]
pairs = [(s, t, n) for s, t, n in pairs if s != t]

# Function extents from config/symbols.txt (the same parser the planner uses).
funcs = P.parse_symbols()
by_addr = sorted(funcs.values(), key=lambda f: f['addr'])
starts = [f['addr'] for f in by_addr]


def function_of(pc):
    i = bisect.bisect_right(starts, pc) - 1
    if i >= 0:
        f = by_addr[i]
        if f['addr'] <= pc < max(f['end'], pc + 1):
            return f
    return None


rows = P.manifest_pcs() | P.replacements()


def covered(pc):
    if pc in rows:
        return 'row'
    f = function_of(pc)
    if f and any(f['addr'] <= r < f['end'] for r in rows):
        return 'row-in-fn'
    return ''


def label(pc):
    f = function_of(pc)
    if not f:
        return '(no function)'
    nm = f.get('name') or ('fn_%08X' % f['addr'])
    return nm + ('' if pc == f['addr'] else ' +0x%X' % (pc - f['addr']))


by_site = collections.defaultdict(list)
for site, target, n in pairs:
    by_site[site].append((target, n))

calls = sum(n for _, _, n in pairs)
print('== %s' % LOG.name)
if summary:
    print('run totals: %d indirect call(s), %d (site,target) pair(s), %d site(s) in the table'
          % summary)
print('raw:        %d pair(s) / %d call(s) fired the lr test' % (raw_pairs, raw_calls))
print('dropped:    %d pair(s) / %d call(s) have target == continuation - a callee RETURNING through'
      ' its caller\'s continuation, not an indirect call' % (len(returning),
                                                             sum(n for _, _, n in returning)))
print('observed:   %d indirect call(s) over %d site(s), %d distinct (site,target) pair(s)'
      % (calls, len(by_site), len(pairs)))

# Classify each site by how many distinct targets it took.
buckets = collections.Counter()
for site, ts in by_site.items():
    d = len(ts)
    buckets['1 target' if d == 1 else ('2-4' if d <= 4 else ('5-16' if d <= 16 else '>16'))] += 1
print('sites by distinct-target count: ' +
      ', '.join('%s=%d' % (k, buckets[k]) for k in ('1 target', '2-4', '5-16', '>16') if buckets[k]))

cov = collections.Counter()
cov_calls = collections.Counter()
for site, ts in by_site.items():
    for target, n in ts:
        k = covered(target) or 'none'
        cov[k] += 1
        cov_calls[k] += n
print('targets already migrated: %d of %d pair(s) (%d of %d call(s))'
      % (cov['row'] + cov['row-in-fn'], len(pairs), cov_calls['row'] + cov_calls['row-in-fn'], calls))
print('  exact row: %d pair(s) / %d call(s); row inside the target function: %d / %d; none: %d / %d'
      % (cov['row'], cov_calls['row'], cov['row-in-fn'], cov_calls['row-in-fn'],
         cov['none'], cov_calls['none']))

targets = collections.Counter()
for site, ts in by_site.items():
    for target, n in ts:
        targets[target] += n
print('\ntop targets by call count:')
for target, n in targets.most_common(12):
    print('  %08X  %-34.34s %9d call(s)  %s' % (target, label(target), n, covered(target) or ''))

print('\ntop sites by call count (targets, then the targets themselves):')
for site, ts in sorted(by_site.items(), key=lambda kv: -sum(n for _, n in kv[1]))[:TOPN]:
    tot = sum(n for _, n in ts)
    fn = function_of(site)
    print('  site %08X  %-32.32s %8d call(s), %d target(s)'
          % (site, (fn['name'] if fn and fn.get('name') else '?'), tot, len(ts)))
    for target, n in sorted(ts, key=lambda x: -x[1])[:6]:
        print('        -> %08X  %-30.30s %7d  %s'
              % (target, label(target), n, covered(target) or ''))

# The question the design needs answered: how many sites could be named statically?
one = [s for s, ts in by_site.items() if len(ts) == 1]
one_calls = sum(sum(n for _, n in by_site[s]) for s in one)
print('\nSITES WITH EXACTLY ONE TARGET: %d of %d (%.1f %% of the indirect calls: %d of %d)'
      % (len(one), len(by_site), 100.0 * one_calls / max(1, calls), one_calls, calls))
