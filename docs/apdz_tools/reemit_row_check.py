"""ROW-LEVEL RE-EMIT CHECK (5c.46 AP-EQ).

`reemit_drift.py` answers "does today's emitter reproduce this FILE" - the right question for a
bodies-only batch and the WRONG one here. Completing a PARTIAL function needs a re-emit that ADDS
the pieces that have no row yet, so the emitted file is legitimately bigger and the file-level diff
is always DIFF. The question that decides whether the batch is safe is narrower:

    for every row this function ALREADY has, does today's emitter reproduce that row's body,
    modulo the FP-guard lines AP-EO's emitter fix added?

If yes, the re-emit only PRUNES NOTHING and ADDS: the existing rows keep their semantics (plus the
guard lines they were missing) and the new rows are emitter output like any other. If no, the batch
would silently change a body that is already accepted, and that row has to be named before anything
is written.

usage:
  python docs/apdz_tools/reemit_row_check.py --pcs 8009BF3C,800761A8
  python docs/apdz_tools/reemit_row_check.py --fns "<pc>:<name>:<src>,..."
"""
import argparse, re, subprocess, sys, pathlib

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

GUARD = re.compile(r'^\s*ppc_fp_available_inline\(')
DEF = re.compile(r'^\w+ tls_native_fn_([0-9A-Fa-f]{8})\(', re.M)


def fn_body(text, pc):
    m = re.search(r'^\w+ tls_native_fn_%08X\(' % pc, text, re.M)
    if not m:
        return None
    i = text.index('{', m.end())
    depth, j = 0, i
    while j < len(text):
        if text[j] == '{':
            depth += 1
        elif text[j] == '}':
            depth -= 1
            if depth == 0:
                break
        j += 1
    return text[m.start():j + 1]


def norm(lines):
    return [re.sub(r'\s+', ' ', l.strip()) for l in lines if l.strip()]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--pcs', help='comma-separated FUNCTION pcs')
    ap.add_argument('--fns', help='the batch spec: <pc>:<name>:<src>,...')
    a = ap.parse_args()
    if a.fns:
        specs = [s.split(':') for s in a.fns.split(',')]
    elif a.pcs:
        specs = [[p, 'fn_%s' % p, 'recomp/native/fn_%s.c' % p] for p in a.pcs.split(',')]
    else:
        ap.error('one of --pcs / --fns is required')

    rows = P.manifest_pcs()
    r = subprocess.run([sys.executable, str(ROOT / 'tools' / 'port_emit_batch.py'),
                        '--fns', ','.join(':'.join(s[:3]) for s in specs)],
                       capture_output=True, text=True, encoding='utf-8', errors='replace',
                       cwd=str(ROOT))
    for line in (r.stdout or '').splitlines():
        if 'EMITTER FAILED' in line or 'REFUSED' in line:
            print('  ' + line.strip())

    total_rows = bad_rows = added = 0
    for s in specs:
        pc = int(s[0], 16)
        em = ROOT / 'build' / ('emit_%s.c' % s[0])
        disk_path = ROOT / 'port' / 'native' / ('fn_%s.c' % s[0])
        if not em.exists() or not disk_path.exists():
            print('SKIP %08X (no emit or no body file)' % pc)
            continue
        em_text = em.read_text(encoding='utf-8', errors='replace')
        disk_text = disk_path.read_text(encoding='utf-8', errors='replace')
        have = sorted({m for m in (int(x.group(1), 16) for x in DEF.finditer(disk_text))})
        emit_pcs = sorted({int(x.group(1), 16) for x in DEF.finditer(em_text)})
        missing = [p for p in emit_pcs if p not in rows]
        print('== %s  %d body(ies) on disk, %d emitted, %d row(s) would be APPENDED: %s'
              % (s[1], len(have), len(emit_pcs), len(missing),
                 ', '.join('%08X' % p for p in missing) or '-'))
        added += len(missing)
        for rp in have:
            A, B = fn_body(disk_text, rp), fn_body(em_text, rp)
            if A is None or B is None:
                print('   MISSING %08X (disk=%s emit=%s)' % (rp, A is not None, B is not None))
                bad_rows += 1
                continue
            aa = [norm([l])[0] for l in A.splitlines() if not GUARD.match(l)]
            bb = [norm([l])[0] for l in B.splitlines() if not GUARD.match(l)]
            total_rows += 1
            if aa != bb:
                bad_rows += 1
                print('   DIFF %08X - the re-emit would change an accepted body' % rp)
                for l in list(__import__('difflib').unified_diff(aa, bb, 'disk', 'emit', n=0,
                                                                 lineterm=''))[:8]:
                    print('      ' + l[:150])
    print('# %d existing row body(ies) checked: %d reproduce, %d would CHANGE ; %d new row(s)'
          % (total_rows, total_rows - bad_rows, bad_rows, added))
    return 1 if bad_rows else 0


if __name__ == '__main__':
    sys.exit(main())
