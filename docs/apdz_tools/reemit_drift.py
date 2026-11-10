"""RE-EMIT DRIFT CHECK (5c.46 AP-EO).

A body-only batch (an emitter fix that must reach the bodies already on disk) rewrites whole bodies,
so it has to PROVE that today's emitter reproduces the file except for the lines the fix adds. This
tool measures exactly that, per function:

  1. dry-emits the function (`tools/port_emit_batch.py --fns ...`, which writes build/emit_<pc>.c),
  2. compares the emitted body with `port/native/fn_<pc>.c` from the FIRST function definition on,
  3. removes every `ppc_fp_available_inline(cpu, ...)` line from BOTH sides and diffs what remains
     (`--strip` selects the pattern; the FP guard is the default because that is the batch it was
     written for).

Classification per function:

  SAME+n   the bodies agree once the stripped lines are removed: a re-emit adds exactly n of them
  SAME+0   already up to date
  DIFF     they disagree somewhere else (a hand-written body, a post-emit text pass, an older
           emitter's rendering, or a file that holds one row while the emitter now renders several)
           -> DO NOT re-emit; the fix has to be inserted by hand
  NO-EMIT  the emitter produced no body (all pieces refused, or the invocation failed)

Two traps this tool exists to avoid, both measured:
  * a STALE `build/emit_<pc>.c` from an earlier run makes a failed invocation look like a match - the
    file is deleted before every invocation;
  * `port_emit_batch.py --fns` is a COMMA-SEPARATED list, and a body header like
    `(0x80051A88, 140 B, game_player.c)` splits a spec and aborts the whole invocation (114
    functions lost their emit file that way) - every field is comma-sanitized here.

usage:
  python docs/apdz_tools/reemit_drift.py --rows logs_ap/fp_guard_remaining.json --safe-out logs_ap/reemit.txt
  python docs/apdz_tools/reemit_drift.py --pcs 8004F5B8,80717C00
  (then: python tools/port_emit_batch.py --write --fns "<the safe list, comma-joined>")
"""
import argparse, difflib, json, pathlib, re, subprocess, sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
FNSTART = re.compile(r'^\w+ tls_native_fn_[0-9A-Fa-f]{8}\(')
DEF = re.compile(r'^\w+ tls_native_fn_([0-9A-Fa-f]{8})\(', re.M)
HEAD = re.compile(r'^/\* Port of (\S+) \(0x([0-9A-Fa-f]{8}), (.*)\)\s*(?:-|$)')


def body_of(text):
    for i, line in enumerate(text.splitlines()):
        if FNSTART.match(line):
            return text.splitlines()[i:]
    return text.splitlines()


def specs_for(pcs):
    """pc -> `<pc>:<name>:<src>` for the body file that defines that row (fields comma-sanitized)."""
    owner = {}
    info = {}
    for f in sorted((ROOT / 'port' / 'native').glob('fn_*.c')):
        text = f.read_text(encoding='utf-8', errors='replace')
        for m in DEF.finditer(text):
            owner[int(m.group(1), 16)] = f
        h = HEAD.search(text)
        info[f] = (h.group(1), h.group(3)) if h else (f.stem, 'recomp/native/%s.c' % f.stem)
    out = []
    for pc in pcs:
        f = owner.get(pc) or (ROOT / 'port' / 'native' / ('fn_%08X.c' % pc))
        name, src = info.get(f, ('fn_%08X' % pc, 'recomp/native/fn_%08X.c' % pc))
        out.append('%08X:%s:%s' % (pc, name.replace(',', ';'), src.replace(',', ';')))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--rows', help='a JSON list of [pc, ...] rows (e.g. from fp_guard_audit --json)')
    ap.add_argument('--pcs', help='comma-separated pcs')
    ap.add_argument('--strip', default=r'^\s*ppc_fp_available_inline\(',
                    help='the regex a re-emit is allowed to add (default: the FP guard)')
    ap.add_argument('--safe-out', help='write the SAFE specs here, one per line')
    ap.add_argument('--groups', type=int, default=12)
    a = ap.parse_args()

    if a.rows:
        pcs = [r[0] for r in json.loads(pathlib.Path(a.rows).read_text(encoding='utf-8'))]
    elif a.pcs:
        pcs = [int(x, 16) for x in a.pcs.split(',')]
    else:
        ap.error('one of --rows / --pcs is required')
    strip = re.compile(a.strip)
    specs = specs_for(pcs)
    seen, uniq = set(), []
    for s in specs:                     # one invocation per body FILE, not per row
        pc = s.split(':')[0]
        if pc not in seen:
            seen.add(pc)
            uniq.append(s)

    results = []
    for k in range(0, len(uniq), a.groups):
        group = uniq[k:k + a.groups]
        for spec in group:
            stale = ROOT / 'build' / ('emit_%s.c' % spec.split(':')[0])
            if stale.exists():
                stale.unlink()
        r = subprocess.run([sys.executable, str(ROOT / 'tools' / 'port_emit_batch.py'),
                            '--fns', ','.join(group)],
                           capture_output=True, text=True, encoding='utf-8', errors='replace',
                           cwd=str(ROOT))
        for line in (r.stdout or '').splitlines():
            if 'EMITTER FAILED' in line:
                print('  ' + line.strip())
        if r.returncode != 0:
            print('# WARNING: a group exited %d; stderr: %s'
                  % (r.returncode, (r.stderr or '').strip().splitlines()[-1:]))

    for spec in uniq:
        pc = spec.split(':')[0]
        em = ROOT / 'build' / ('emit_%s.c' % pc)
        disk = ROOT / 'port' / 'native' / ('fn_%s.c' % pc)
        if not em.exists():
            results.append((pc, 'NO-EMIT', 0, []))
            continue
        if not disk.exists():
            results.append((pc, 'NO-BODY', 0, []))
            continue
        new = body_of(em.read_text(encoding='utf-8', errors='replace'))
        old = body_of(disk.read_text(encoding='utf-8', errors='replace'))
        n_new = sum(1 for l in new if strip.match(l))
        n_old = sum(1 for l in old if strip.match(l))
        aa = [l for l in old if not strip.match(l)]
        bb = [l for l in new if not strip.match(l)]
        d = [] if aa == bb else list(difflib.unified_diff(aa, bb, 'disk', 'emit', n=0,
                                                          lineterm=''))[:12]
        results.append((pc, 'SAME' if aa == bb else 'DIFF', n_new - n_old, d))

    same = [r for r in results if r[1] == 'SAME']
    print('# %d function(s): %d SAME (%d adding lines, %d lines total), %d DIFF, %d NO-EMIT'
          % (len(results), len(same), sum(1 for r in same if r[2] > 0), sum(r[2] for r in same),
             sum(1 for r in results if r[1] == 'DIFF'),
             sum(1 for r in results if r[1] == 'NO-EMIT')))
    for pc, kind, nd, d in results:
        if kind != 'SAME' or nd < 0:
            print('%s %s (%+d)' % (kind, pc, nd))
            for l in d:
                print('    ' + l[:160])
    if a.safe_out:
        bypc = {s.split(':')[0]: s for s in uniq}
        todo = [r[0] for r in same if r[2] > 0]
        pathlib.Path(a.safe_out).write_text('\n'.join(bypc[p] for p in todo) + '\n', encoding='utf-8')
        print('# wrote %s (%d function(s) safe to re-emit, %d line(s) to add)'
              % (a.safe_out, len(todo), sum(r[2] for r in same if r[2] > 0)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
