"""APPEND THE MISSING PIECES OF A HAND-WRITTEN FUNCTION (5c.46 AP-EQ).

`port_emit_batch.py` refuses to overwrite a body that does not carry the emitter's own
`EMITTED by tools/port_emit_pieces.py` stamp - correctly: a hand-written body carries decisions the
emitter cannot reproduce (a deliberately omitted spill, a raw-bits constant, an `a`/`b` argument
pair). But that refusal also blocks the LOWER-risk half of a partial function: the pieces that have
NO row at all can simply be emitted BESIDE the hand-written bodies.

`atn_Model_loadNodeMatrices` (0x8009B9E8, 1.328 % of sampled dispatches) is the measured case: the
file on disk holds NINE hand-written bodies, the emitter renders ALL THIRTEEN pieces today, and the
four it cannot install are the four the original author refused as "the multi-exit shape AP-CT 4 says
the manifest cannot express yet" - a form the planner gained afterwards (AP-DH's REGION).

So the four go into a SECOND file for the same function, `<stem>_b.c`, with their own copy of the
emitted preamble: the preamble's helpers are `static`, so two files may each have one, and no
hand-written byte is touched. This tool derives the new file from the emitter's own output (never
from a template), appends only rows the manifest does not have, and keeps the two manifest copies
byte-identical.

usage:
  python docs/apdz_tools/append_pieces.py --fns "8009B9E8:atn_Model_loadNodeMatrices:game_reticle.c"
  python docs/apdz_tools/append_pieces.py --fns "..." --write
"""
import argparse, pathlib, re, subprocess, sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

DEF = re.compile(r'^\w+ tls_native_fn_([0-9A-Fa-f]{8})\(', re.M)
PN = ROOT / 'port' / 'native' / 'manifest.tsv'
MF = ROOT / 'build' / 'manifest_full.tsv'


def manifest_pcs():
    out = set()
    for line in PN.read_text(encoding='utf-8').splitlines():
        m = re.match(r'^#?(0x[0-9A-Fa-f]{8})\s', line)
        if m:
            out.add(int(m.group(1), 16))
    return out


def hooked_pcs():
    rep = (ROOT / 'recomp' / 'replacements.c').read_text(encoding='utf-8', errors='replace')
    return {int(m.group(1), 16) for m in re.finditer(r'^\s*case (0x[0-9A-Fa-f]+):', rep, re.M)}


def split_emitted(text):
    """(preamble, {pc: body}) from an emitted file: everything before the first definition, minus the
    `// PORT-ROW:` comment block — that block lists every row of the FUNCTION, and this file defines
    only some of them, so carrying all thirteen would claim bodies that are not here."""
    starts = [(m.start(), int(m.group(1), 16)) for m in DEF.finditer(text)]
    if not starts:
        return text, {}
    pre = text[:starts[0][0]]
    pre = '\n'.join(l for l in pre.splitlines() if not l.startswith('// PORT-ROW:')).rstrip('\n') + '\n\n'
    bodies = {}
    for k, (pos, pc) in enumerate(starts):
        end = starts[k + 1][0] if k + 1 < len(starts) else len(text)
        bodies[pc] = text[pos:end]
    return pre, bodies


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--fns', required=True, help='<pc>:<name>:<src> (the batch spec, comma-separated)')
    ap.add_argument('--write', action='store_true')
    a = ap.parse_args()

    specs = [s.split(':') for s in a.fns.split(',')]
    # A dry batch run still writes build/emit_<pc>.c and .rows - it just does not install them.
    r = subprocess.run([sys.executable, str(ROOT / 'tools' / 'port_emit_batch.py'),
                        '--fns', a.fns], capture_output=True, text=True, encoding='utf-8',
                       errors='replace', cwd=str(ROOT))
    for line in (r.stdout or '').splitlines():
        print('  ' + line.strip())

    rows_now = manifest_pcs()
    hooked = hooked_pcs()
    pending = []
    for pc_hex, name, src in specs:
        pc = int(pc_hex, 16)
        em = ROOT / 'build' / ('emit_%s.c' % pc_hex)
        rowsf = ROOT / 'build' / ('emit_%s.c.rows' % pc_hex)
        if not em.exists() or not rowsf.exists():
            print('# %s: no emitted file - the batch refused it' % name)
            continue
        text = em.read_text(encoding='utf-8', errors='replace')
        pre, bodies = split_emitted(text)
        disk = ROOT / 'port' / 'native' / ('fn_%s.c' % pc_hex)
        on_disk = set()
        if disk.exists():
            on_disk = {int(m.group(1), 16) for m in DEF.finditer(disk.read_text(encoding='utf-8',
                                                                              errors='replace'))}
        missing = [p for p in sorted(bodies) if p not in rows_now]
        blocked = [p for p in missing if p in hooked]
        missing = [p for p in missing if p not in hooked]
        print('== %s (0x%08X): %d emitted, %d body(ies) on disk, %d row(s) to append: %s'
              % (name, pc, len(bodies), len(on_disk), len(missing),
                 ', '.join('%08X' % p for p in missing) or '-'))
        if blocked:
            print('   skipped (a hand-written hook in replacements.c): %s'
                  % ', '.join('%08X' % p for p in blocked))
        if not missing:
            continue
        target = ROOT / 'port' / 'native' / ('fn_%s_b.c' % pc_hex)
        head = (
            '/* Port of %s (0x%08X, %s) - THE %d PIECES THE HAND-WRITTEN BODY COULD NOT TAKE, EMITTED by\n'
            ' * tools/port_emit_pieces.py (5c.46 AP-EQ). The file `fn_%s.c` holds %d hand-written bodies and\n'
            ' * is left UNTOUCHED: its header records the deliberate choices (a `psq_st` spill whose reload is\n'
            ' * overwritten by the following `lfd`, and so on), and `port_emit_batch.py` refuses to overwrite a\n'
            ' * body without its own `EMITTED by` stamp. These pieces had NO row at all, so they are emitted\n'
            ' * BESIDE those bodies, with their own copy of the emitted preamble (its helpers are `static`, so\n'
            ' * two files may each hold one). `tools/port_emit_batch.py` would not install them: the four are\n'
            ' * the pieces that header lists as REFUSED for "the multi-exit shape AP-CT 4 says the manifest\n'
            ' * cannot express yet" - a form the planner gained afterwards (AP-DH REGION), so they render now.\n'
            ' */\n') % (name, pc, src, len(missing), pc_hex, len(on_disk))
        pending.append((target, head + pre + ''.join(bodies[p] for p in missing)))
        for p in missing:
            # the row line itself comes from the emitter's own .rows file, so its atoms are not re-typed
            line = next(l for l in rowsf.read_text(encoding='utf-8').splitlines()
                        if re.match(r'^0x%08X\s' % p, l))
            pending.append(('row', (pc_hex, name, src, line)))

    if not a.write:
        for item in pending:
            if item[0] != 'row':
                print('# would write %s (%d byte(s))' % (item[0].name, len(item[1])))
        print('# dry run - nothing written (--write to apply)')
        return 0

    written = []
    man = []
    for target, text in [x for x in pending if x[0] != 'row']:
        assert not target.exists(), '%s already exists - remove it first' % target.name
        target.write_text(text, encoding='utf-8', newline='\n')
        written.append(target.name)
    groups = {}
    for _t, meta in [x for x in pending if x[0] == 'row']:
        groups.setdefault(meta[:3], []).append(meta[3])
    for (pc_hex, name, src), lines in groups.items():
        man.append('# ---- %s (0x%s, %s): the pieces the hand-written body could not take, EMITTED from the '
                   'plan (5c.46 AP-EQ, second file), %d new row(s).' % (name, pc_hex, src, len(lines)))
        man.extend(lines)
    before = PN.read_text(encoding='utf-8')
    if man:
        with PN.open('a', encoding='utf-8', newline='\n') as fh:
            fh.write('\n'.join(man) + '\n')
        after = PN.read_text(encoding='utf-8')
        assert after.startswith(before), 'the append rewrote existing manifest lines'
        with MF.open('a', encoding='utf-8', newline='\n') as fh:
            fh.write(after[len(before):])
        assert PN.read_text(encoding='utf-8') == MF.read_text(encoding='utf-8'), 'copies disagree'
    en = sum(1 for l in PN.read_text(encoding='utf-8').splitlines()
             if re.match(r'^0x[0-9A-Fa-f]{8}\s', l))
    print('# wrote %s ; appended %d row(s) ; enabled rows now %d ; copies byte-identical'
          % (', '.join(written), len(man) - len(groups), en))
    return 0


if __name__ == '__main__':
    sys.exit(main())
