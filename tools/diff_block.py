#!/usr/bin/env python3
"""diff_block.py - a per-INSTRUCTION differ between the generated CHUNK's C (ground truth) and
a native body emitted from it, for one REGION.

Every defect a region form has found so far (the missing entry, stwux, CR0 on a record form) was
visible as a per-instruction disagreement.  What this differ tolerates is only the MECHANICAL:
`ctx->` for `cpu->`, the helper spellings, the `ctx->pc = ...;` bookkeeping only the chunk needs,
the counted-loop helper call (whose decrement the chunk pays inside `loop_<head>()`), and where
the decrement line sits (the chunk writes it before the instruction comment, the body after the
label).

Two modes:
  (default)   structure only - every address present on both sides, same decrement, same insn
  --c         also compare the C statements, normalised (noisy: `or rX,rY,rY` becomes an
              assignment, the chunk computes `ea` in a variable, the chunk calls tls_store_note);
              use it to eyeball one block, not to gate a region.

Usage: python build/diff_block.py <chunk.c> <body.c> --from <pc> [--to <pc>] [--c]
Exit code 0 = no disagreement.
"""
import sys, re, collections

def norm(s):
    s = s.strip()
    s = s.replace('dolrecomp_rotl32', 'rotl32').replace('tls_rotl32', 'rotl32')
    s = s.replace('tls_oracle_chain_threshold()', 'BUDGET')
    s = s.replace('-(s64)DOLRECOMP_C_LOOP_CYCLE_BUDGET', 'BUDGET')
    s = re.sub(r'\bctx->', 'X.', s); s = re.sub(r'\bcpu->', 'X.', s)
    s = re.sub(r'\bctx\b', 'X', s); s = re.sub(r'\bcpu\b', 'X', s)
    s = re.sub(r'(\d+)[uU]\b', r'\1', s)
    s = re.sub(r'\(\s*u32\s*\)\s*\(\s*s32\s*\)\s*\(?\s*(-?\d+)\s*\)?', r'\1', s)
    s = re.sub(r'\(\s*u32\s*\)\s*\(?\s*(-?\d+)\s*\)?', r'\1', s)
    s = re.sub(r'\(\s*s32\s*\)\s*\(?\s*(-?\d+)\s*\)?', r'\1', s)
    s = re.sub(r'\(s16\)', '', s); s = re.sub(r'\(s8\)', '', s)
    s = re.sub(r'\(u64\)', '', s); s = re.sub(r'\(s64\)', '', s)
    s = s.replace('X.gpr[', 'g').replace('X.fpr[', 'f')
    s = re.sub(r'\s+', ' ', s)
    s = s.replace('( ', '(').replace(' )', ')').replace(' ,', ',')
    s = re.sub(r'0x0+([0-9A-Fa-f])', lambda m: '0x' + m.group(1).upper(), s)
    return s

def strip_comments(s):
    return re.sub(r'/\*.*?\*/', '', s)

def chunk_insns(text):
    out = collections.OrderedDict()
    cur = None; mn = ops = ''; stmts = []; dc = None; pending = None
    def flush():
        nonlocal cur
        if cur is not None:
            out[cur] = dict(dc=dc, mn=mn, ops=ops, stmts=sorted(s for s in stmts if s))
        cur = None
    for raw in text.split('\n'):
        line = strip_comments(raw).strip()
        m = re.match(r'^//\s*([0-9A-Fa-f]{8}):\s*(\S+)\s*(.*)$', raw.strip())
        if m:
            flush(); cur = m.group(1).upper(); mn = m.group(2); ops = m.group(3).strip()
            stmts = []; dc = pending; pending = None
            continue
        if 'downcount' in line:
            d = re.search(r'-=\s*(\d+)', line)
            if d: pending = int(d.group(1))
            continue
        if cur is None: continue
        if re.match(r'^label_([0-9A-Fa-f]{8}):?$', line): continue
        if re.match(r'^X\.pc\s*=', line): continue
        if line in ('', '{', '}', '};'): continue
        stmts.append(norm(line))
    flush()
    return out

def body_insns(text, vocab=None):
    out = collections.OrderedDict()
    cur = None; dc = None; stmts = []; mn = ops = ''
    def flush():
        nonlocal cur
        if cur is not None:
            out[cur] = dict(dc=dc, mn=mn, ops=ops, stmts=sorted(s for s in stmts if s))
        cur = None
    for raw in text.split('\n'):
        m = re.match(r'^label_([0-9A-Fa-f]{8}):;\s*(.*)$', raw.strip())
        if m:
            flush(); cur = m.group(1).upper(); dc = None; stmts = []; mn = ops = ''
            rest = m.group(2)
            c = re.search(r'/\*\s*(\S+)\s+(\S[^*]*?)\s*\*/', rest)
            if c and (vocab is None or c.group(1) in vocab): mn, ops = c.group(1), c.group(2)
            if 'downcount' in rest:
                d = re.search(r'-=\s*(\d+)', rest)
                if d: dc = int(d.group(1))
            continue
        if cur is None: continue
        if not mn:
            c = re.search(r'/\*\s*(\S+)\s+(\S[^*]*?)\s*\*/', raw)
            if c and 'downcount' not in raw and (vocab is None or c.group(1) in vocab):
                mn, ops = c.group(1), c.group(2)
        line = strip_comments(raw).strip()
        if not line or line in ('{', '}', '};'): continue
        if 'downcount' in line:
            d = re.search(r'-=\s*(\d+)', line)
            if d: dc = int(d.group(1))
            continue
        stmts.append(norm(line))
    flush()
    return out

def main():
    chunk_path, body_path = sys.argv[1], sys.argv[2]
    lo = hi = None; want_c = '--c' in sys.argv
    a = sys.argv[3:]
    for i, x in enumerate(a):
        if x == '--from': lo = a[i+1].upper()
        if x == '--to': hi = a[i+1].upper()
    C = chunk_insns(open(chunk_path, encoding='utf-8', errors='replace').read())
    vocab = {c['mn'] for c in C.values() if c['mn']}
    B = body_insns(open(body_path, encoding='utf-8', errors='replace').read(), vocab)
    addrs = sorted(x for x in set(C) | set(B) if x >= lo and (hi is None or x <= hi))
    bad = 0
    for ad in addrs:
        c, b = C.get(ad), B.get(ad)
        if c is None:
            print(f'{ad}: ONLY IN BODY   {b["mn"]} {b["ops"]}   dc={b["dc"]}'); bad += 1; continue
        if b is None:
            print(f'{ad}: ONLY IN CHUNK  {c["mn"]} {c["ops"]}   dc={c["dc"]}'); bad += 1; continue
        if c['dc'] != b['dc']:
            print(f'{ad}: DC chunk={c["dc"]} body={b["dc"]}  ({c["mn"]} {c["ops"]})'); bad += 1
        def canon(mn, ops):
            ops = re.sub(r'\s*,\s*', ',', ops.strip())
            if mn and mn[0].isdigit(): mn = 'bc'
            return (mn, ops)
        # The body's trailing comment is optional for an instruction the emitter renders as a bare
        # `return <pc>` (a yield head, a `blr`): its mnemonic is implied by the shape. Compare it only
        # when the body states one, so a clean region exits 0.
        if b['mn'] and canon(c['mn'], c['ops']) != canon(b['mn'], b['ops']):
            print(f'{ad}: INSN chunk="{c["mn"]} {c["ops"]}" body="{b["mn"]} {b["ops"]}"')
            bad += 1
        if want_c and c['stmts'] != b['stmts']:
            cs, bs = set(c['stmts']), set(b['stmts'])
            print(f'{ad}: C differs ({c["mn"]} {c["ops"]})')
            for x in c['stmts']:
                if x not in bs: print(f'    chunk: {x}')
            for x in b['stmts']:
                if x not in cs: print(f'    body : {x}')
            bad += 1
    print(f'{len(addrs)} instruction(s) compared, {bad} disagreement(s)')
    sys.exit(1 if bad else 0)

if __name__ == '__main__':
    main()
