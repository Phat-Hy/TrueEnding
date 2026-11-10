"""THE FP-GUARD AUDIT (5c.46 AP-EO).

`ppc_fp_available_inline` is not a check in this core - it is a guest MSR WRITE:

    bool ppc_fp_available(CPUState* cpu, u32 cia) { cpu->msr |= 0x00002000u; return true; }

and `tools/DolRecomp/src/backend/emitter.c` puts `if (!ppc_fp_available_inline(ctx, <pc>)) return;`
before EVERY FP instruction it lifts. 5c.46 AP-EE found this the hard way: `memcpy`'s row disagreed
on **msr** on 6 of 502 139 calls while pc, lr and every store agreed. The emitter was fixed, but **a
fixed emitter does not rewrite the bodies already on disk**, so every body written before AP-EE omits
the guard and diverges on exactly the calls that enter with FP DISABLED.

This audit measures the class without touching a file: for every ENABLED row it takes the row's
region from the planner, counts the FP-guarded sites the CHUNK has inside it (read off the chunk
text: `ppc_fp_available_inline(ctx, 0x<pc>u)`), and counts the guards the BODY actually emits (brace-
matched `u32 tls_native_fn_<pc>(...) { ... }`). The three classes:

    MISSING   the region has FP sites and the body emits NO guard  -> the latent, one re-emit each
    PARTIAL   the body emits some but not all                      -> same
    OK        the counts agree (or the region has no FP site)

`--json` writes the full list for a slice; `--only-missing` prints just the affected rows.
"""
import re, sys, json, argparse
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

GUARD = re.compile(r'ppc_fp_available_inline\(ctx, 0x([0-9A-Fa-f]{8})u\)')
BODY = re.compile(r'u32 tls_native_fn_([0-9A-Fa-f]{8})\(CPUState\* cpu[^)]*\)\s*\{')


def chunk_guards():
    sites = set()
    for f in (ROOT / 'build' / 'recomp' / 'generated' / 'chunks').glob('*.c'):
        for m in GUARD.finditer(f.read_text(encoding='utf-8', errors='replace')):
            sites.add(int(m.group(1), 16))
    return sites


def body_guards():
    """{row pc: number of `ppc_fp_available_inline(cpu, ...)` calls in that row's body function}"""
    out = {}
    files = sorted((ROOT / 'port' / 'native').glob('*.c'))
    for f in files:
        text = f.read_text(encoding='utf-8', errors='replace')
        for m in BODY.finditer(text):
            pc = int(m.group(1), 16)
            depth, i = 0, m.end() - 1
            while i < len(text):
                c = text[i]
                if c == '{':
                    depth += 1
                elif c == '}':
                    depth -= 1
                    if depth == 0:
                        break
                i += 1
            out[pc] = text.count('ppc_fp_available_inline(cpu', m.end(), i)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--json')
    ap.add_argument('--only-missing', action='store_true')
    a = ap.parse_args()

    chunks = P.Chunks()
    funcs = P.parse_symbols()
    rows = sorted(P.manifest_pcs())
    cg = chunk_guards()
    bg = body_guards()
    print('# chunk FP-guarded site(s): %d ; row body function(s) found: %d' % (len(cg), len(bg)))

    n_ok = n_missing = n_partial = n_nofp = 0
    hits = []
    for pc in rows:
        f = funcs.get(pc)
        expect = 0
        if f is not None and f.get('end'):
            pieces, _calls = P.plan(funcs, chunks, f)
            piece = next((p for p in pieces if p['pc'] == pc), None)
            if piece is not None:
                members, _e, _c, _y, bad = P.region_of(chunks, pc)
                if not bad:
                    expect = len({a for a, _m, _o in members} & cg)
        have = bg.get(pc)
        if expect == 0:
            n_nofp += 1
            continue
        if have is None:
            hits.append((pc, expect, -1))
            n_missing += 1
        elif have == 0:
            hits.append((pc, expect, 0))
            n_missing += 1
        elif have < expect:
            hits.append((pc, expect, have))
            n_partial += 1
        else:
            n_ok += 1
    print('# %d row(s): %d with no FP site in the region, %d OK, %d MISSING, %d PARTIAL'
          % (len(rows), n_nofp, n_ok, n_missing, n_partial))
    print('#   (a body of -1 means NO body function of that pc was found at all)')
    for pc, expect, have in hits:
        print('0x%08X  fp site(s) in the region %d, guards in the body %s'
              % (pc, expect, 'none' if have < 0 else have))
    if a.json:
        Path(a.json).write_text(json.dumps(hits), encoding='utf-8')
        print('# wrote %s (%d row(s))' % (a.json, len(hits)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
