"""Batch emitter (5c.46 AP-DB, reused by AP-DC): emit the piece rows for a list of functions with the
translator table, write the bodies, and append the manifest block. Same shape as AP-DA's
emit_many.py - the plan is cached, the emitter writes the bodies and the row templates, and this
script assembles the file head + the manifest excerpt.

    python tools/port_emit_batch.py [--write] [--only pc,...]
    python tools/port_emit_batch.py --write --fns "8007642C:fn_8007642C:game_sequence.c,8022C9C8:fn_8022C9C8:game_res_model.c"

The function list is an argument because a batch is a *choice* (tools/port_survey_queue.py prices the
queue); the default below is the previous batch's, kept as a worked example.
"""
import subprocess, re, sys, io, contextlib, importlib.util, pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

# (pc, symbol, source file) - the AP-DB batch, as a worked example. Override with --fns.
FNS = [('8022DD1C', 'fn_8022DD1C', 'game_res_model.c'),
       ('80073194', 'fn_80073194', 'game_sequence.c'),
       ('8009CC28', 'fn_8009CC28', 'game_reticle.c'),
       ('80200ED0', 'fn_80200ED0', 'game_system_profile.c')]

only = None
for i, a in enumerate(sys.argv):
    if a == '--only':
        only = set(x.lower() for x in sys.argv[i + 1].split(','))
    if a == '--fns':
        FNS = []
        for spec in sys.argv[i + 1].split(','):
            pc, name, src = spec.split(':')
            FNS.append((pc.strip(), name.strip(), src.strip()))
FNS = [f for f in FNS if only is None or f[0].lower() in only]

chunks, funcs = P.Chunks(), P.parse_symbols()

# 1. Cache each function's --plan --asm (the emitter's only input).
for pc, name, _ in FNS:
    plan = ROOT / 'build' / ('plan_%s.txt' % pc)
    f = P.find_function(funcs, '0x' + pc)
    pieces, calls = P.plan(funcs, chunks, f)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        P.describe(funcs, f, pieces, calls, chunks, True, False)
    plan.write_text(buf.getvalue(), encoding='utf-8', newline='\n')
    print('plan %s: %d pieces, %d instructions' % (pc, len(pieces), len(buf.getvalue().splitlines())))

# 2. Emit bodies + rows.
man, total = [], 0
for pc, name, src_file in FNS:
    plan = ROOT / 'build' / ('plan_%s.txt' % pc)
    out = ROOT / 'build' / ('emit_%s.c' % pc)
    r = subprocess.run([sys.executable, str(ROOT / 'tools' / 'port_emit_pieces.py'), str(plan),
                        str(out), name, '--write'], capture_output=True, text=True,
                       encoding='utf-8', errors='replace')
    doc = r.stdout or r.stderr
    m = re.search(r'emitted (\d+) piece\(s\), refused (\d+)', doc)
    if not m:
        print('%-32s EMITTER FAILED: %s' % (name, doc.splitlines()[-1] if doc else '?'))
        continue
    n_em, n_rf = int(m.group(1)), int(m.group(2))
    if n_em == 0 or '--write' not in sys.argv:
        print('%-32s emitted %d, refused %d -> %s' % (name, n_em, n_rf,
                                                       'skipped' if n_em == 0 else 'dry run'))
        continue
    head = (
        '/* Port of %s (0x%s, %s) - %d of its pieces, EMITTED by tools/port_emit_pieces.py from\n'
        ' * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the\n'
        ' * translator\'s fixed table, which for the arithmetic/paired-single families calls THE SAME CORE\n'
        ' * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /\n'
        ' * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.\n'
        ' * %d pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a\n'
        ' * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,\n'
        ' * with each exit the body\'s own hand-over - so one row covers a piece that can end at any one of\n'
        ' * several calls, or at a call on one path and its own return on another.\n'
        ' *\n'
        ' * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its\n'
        ' * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the\n'
        ' * rows are verified on the pc they continue at, the lr the callee returns through, and the stores\n'
        ' * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.\n'
        ' */\n') % (name, pc, src_file, n_em, n_rf)
    body = (out.with_suffix('.c')).read_text(encoding='utf-8')
    # 5c.46 AP-DG: NEVER OVERWRITE A HAND-WRITTEN BODY. The wholesale rewrite below is safe for a body
    # this tool wrote (the emitter is deterministic, so every row that already had one gets a
    # byte-identical body back - AP-DD 4), but a HAND-written body is not: measured, one run of this
    # batch rewrote port/native/fn_8071C420.c down to the two pieces the table could render and dropped
    # the loop in the third, leaving a manifest row pointing at a function that no longer existed. The
    # emitter stamps its own header, and anything without that stamp is left alone.
    target = ROOT / 'port' / 'native' / ('fn_%s.c' % pc)
    # 5c.46 AP-EU: THE STAMP TEST WAS ONE EXACT STRING, AND `fn_80071E04.c` FAILED IT. That file IS
    # emitted - its own header says so, in the older words ("THIS FILE IS EMITTED, NOT TYPED.
    # `tools/port_emit_pieces.py` reads ...") - but it predates this tool's current head, so the
    # guard refused it and a 23-row append silently came out as 0 rows with an exit code of 0. Two
    # stamps are accepted now, and the scan covers the header (up to the first `#include`) instead of
    # a fixed 400 characters, because a long prose header can push a stamp past it. A HAND-written
    # body matches neither phrase.
    target_head = target.read_text(encoding='utf-8', errors='replace') if target.exists() else ''
    cut = target_head.find('#include')
    target_head = target_head[:cut if cut > 0 else 2000]
    if target.exists() and not any(s in target_head for s in (
            'EMITTED by tools/port_emit_pieces.py', 'THIS FILE IS EMITTED, NOT TYPED')):
        print('%-32s REFUSED to overwrite a hand-written body: %s' % (name, target.name))
        continue
    target.write_text(head + body, encoding='utf-8', newline='\n')
    rows = (ROOT / 'build' / ('emit_%s.c.rows' % pc)).read_text(encoding='utf-8').splitlines()
    # 5c.46 AP-DD: a re-emit of an ALREADY-migrated function (e.g. one whose refused piece the table
    # can now render) must add only the rows the manifest does not have yet, or the same pc would be
    # dispatched twice. The body file is rewritten wholesale, which is safe: the emitter is
    # deterministic, so every row that already had one gets a byte-identical body back.
    known = set()
    for line in (ROOT / 'port' / 'native' / 'manifest.tsv').read_text(encoding='utf-8').splitlines():
        # 5c.46 AP-EO: A HELD ROW IS STILL A ROW. This used to match only ENABLED lines, so a pc
        # whose row is COMMENTED (held by measurement, or `UNPROVEN`) was not "known" and a re-emit
        # appended a fresh ENABLED copy of it - i.e. a re-emit could silently UN-HOLD a row. Measured
        # on the AP-EO FP-guard re-emit: 59 rows were appended for pieces the manifest had never had
        # (none of them held, so no hold was actually reversed that time), which is the safe side of
        # a mechanism that is one line from the unsafe one.
        m2 = re.match(r'^#?(0x[0-9A-Fa-f]{8})\s', line)
        if m2:
            known.add(int(m2.group(1), 16))
    # 5c.46 AP-DM: A PC THAT ALREADY HAS A HAND-WRITTEN HOOK CANNOT ALSO HAVE A ROW. The manifest's
    # cases are #include'd inside the SAME `switch (address)` as recomp/replacements.c's legacy hooks
    # (tools/gen_repl_gate.py asserts the labels are unique), and a hook may carry behaviour a row
    # would have to reproduce - 0x80091684 SKIPS the original entirely on one condition. So a row for
    # such a pc is skipped here rather than discovered as a duplicate case label at build time.
    rep = (ROOT / 'recomp' / 'replacements.c').read_text(encoding='utf-8', errors='replace')
    hooked = {int(m.group(1), 16) for m in re.finditer(r'^\s*case (0x[0-9A-Fa-f]+):', rep, re.M)}
    fresh = [r for r in rows if int(r.split()[0], 16) not in known]
    skipped = [r for r in fresh if int(r.split()[0], 16) in hooked]
    fresh = [r for r in fresh if int(r.split()[0], 16) not in hooked]
    if skipped:
        print('%-32s %d row(s) skipped: the pc has a hand-written hook in replacements.c (%s)'
              % (name, len(skipped), ', '.join(r.split()[0] for r in skipped)))
    man.append('# ---- %s (0x%s, %s): %d of its pieces, EMITTED from the plan (%d refused), %d new row(s).'
               % (name, pc, src_file, n_em, n_rf, len(fresh)))
    man.extend(fresh)
    total += len(fresh)
    print('%-32s emitted %d, refused %d -> %d new row(s) (%d already had one)'
          % (name, n_em, n_rf, len(fresh), n_em - len(fresh)))

if '--write' in sys.argv and man and total:
    with (ROOT / 'port' / 'native' / 'manifest.tsv').open('a', encoding='utf-8', newline='\n') as fh:
        fh.write('\n'.join(man) + '\n')
    print('appended %d rows to port/native/manifest.tsv' % total)
elif '--write' in sys.argv:
    # 5c.46 AP-DH: a re-emit that finds every row already in the manifest must not append its
    # comment blocks either - the first version did, so one no-op re-run left the manifest with a
    # second copy of 37 '# ---- <function>' headers and 0 rows under them.
    print('appended 0 rows to port/native/manifest.tsv (nothing new)')
