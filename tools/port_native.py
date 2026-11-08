"""port_native - turn port/native/manifest.tsv into the replacement switch and its declarations.

WHY A MANIFEST. The runner already has the mechanism the native port needs: a guest PC can be
intercepted and a C function run in its place (recomp/replacements.c, exact-address gate). What it
did not have is a way for that set to grow without hand-editing a 9 400-line switch. This script
makes `port/native/manifest.tsv` the only thing to touch, and emits:

    recomp/tls_native_decls.h     extern declarations, included near the top of replacements.c
    recomp/tls_native_cases.inc   `case 0x...:` blocks, included inside the address switch

`tools/gen_repl_gate.py` also scans the cases file, so an address in the manifest is always in the
dispatch gate - a replacement that the gate skips would return 0 and never run.

THE ACCEPTANCE PROTOCOL (5c.46 AP-CJ). A migrated function shifts the guest's own frame progress,
because the runner truncates every frame at a block budget: the native body consumes 0 dispatches
where the original consumed 1 (or more), so the guest gets further through its work every frame and
the picture moves. Every case therefore carries a differential oracle, and the oracle's run is also
the block/cycle METER for phase-neutral charging:

    TLS_NATIVE_CHECK=1    re-run the ORIGINAL and report a [NativeCheck] MISMATCH on a differing r3
    TLS_NATIVE_CHARGE=1   charge the original's block count (1 + guard) to `g_native_charged_blocks`,
                          which host_runner.c adds to the frame's block total, and the original's
                          decrementer usage to ctx->downcount - so the budget cuts at the same guest
                          point and the loop-suspend pattern is unchanged
    TLS_NATIVE_TRACE=N    print the first N calls with lr + args + the oracle's block count

A migration is ACCEPTED when the gate passes with `TLS_NATIVE_CHARGE=1` under `TLS_NATIVE_CHECK=1`
with zero mismatches AND zero [NativeMem] mismatches; performance is measured with charging OFF
(that is the real frame-rate number, and its picture is expected to move until the budget stops
binding).

STORES (5c.46 AP-CK). The oracle re-runs the ORIGINAL against the SAME guest RAM, so re-running a
function that writes memory would write twice. The generated case therefore calls
`tls_native_probe()` before the native body and `tls_native_verify()` after it (host_runner.c):
probe arms the guest-write journal, runs the original at entry state, captures the bytes it left,
ROLLS THEM BACK in reverse order, charges its blocks/cycles, and arms the journal for the native
body; verify compares the native body's stores against the original's byte for byte over the union
of both sides' writes, so a migration is accepted on its STORES as well as on its result. Stores
that cannot be undone (MMIO / the GX FIFO, reported as NON-RAM-STORE) make the run unacceptable.

Usage: python tools/port_native.py [--check]
"""
import argparse
import io
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
MANIFEST = ROOT / 'port' / 'native' / 'manifest.tsv'
DECLS = ROOT / 'recomp' / 'tls_native_decls.h'
CASES = ROOT / 'recomp' / 'tls_native_cases.inc'

INT_TYPES = ('s32', 'u32', 's64', 'u64')
FLOAT_TYPES = ('f32', 'f64')

# The recompiled chunk that contains a pc - the same map host_runner.c's tls_chunk_base() and
# tools/port_split_bl.py use. It is what decides whether a call's target was a dispatch (another
# chunk: the chassis ran the callee) or an in-chunk goto (the callee ran inside the same block).
TEXT_CHUNK_BASE = 0x800081C0
CHUNK_SIZE = 0x4000


def chunk_base(pc):
    if pc < TEXT_CHUNK_BASE:
        return 0x80004000
    return TEXT_CHUNK_BASE + ((pc - TEXT_CHUNK_BASE) // CHUNK_SIZE) * CHUNK_SIZE


def load():
    rows = []
    for line in MANIFEST.read_text(encoding='utf-8').splitlines():
        line = line.split('#', 1)[0].strip()
        if not line:
            continue
        f = line.split()
        # 4 columns; 5 for a `pc` row that names the pc its control transfer leaves to (a tail call,
        # 5c.46 AP-CP); 6 for a CALL PIECE, which adds the pc its callee must return to (the
        # continuation, 5c.46 AP-CQ). A piece row is one half of a `bl` caller cut at its call
        # sites - see port/native/manifest.tsv's header and tools/port_split_bl.py.
        if len(f) not in (4, 5, 6):
            raise SystemExit('manifest row needs 4, 5 or 6 columns: %r' % line)
        pc, fn, ret, args = f[:4]
        stop = None
        ret_piece = False
        cont = int(f[5], 16) if len(f) == 6 else None
        lr_slot = None
        yield_heads = []
        dyn = False
        selfdc = False
        if len(f) >= 5:
            # 5c.46 AP-DE: `ret:<off>` in the 5th column marks a RETURNING piece - a split's last
            # piece, which ends in `blr` and returns the CALLER's lr from `[r1 + off]`. A bare hex 5th
            # column is a TAIL target (AP-CP), so the two cannot be confused, and the token is what
            # routes the row to tls_native_probe_piece_return(), which replaces that slot with the
            # oracle sentinel for the duration of the original's run (see host_runner.c).
            # 5c.46 AP-DI: the column is an ATOM LIST - a region that both returns through its frame
            # slot AND hands a loop head over says both (`ret:52,yield:0x800694B8`). `yield:<hex>` is
            # a back edge the body hands the pc over at; the probe stops the original at every one of
            # them, which is what makes a loop region checkable.
            for atom in f[4].split(','):
                a = atom.strip()
                low = a.lower()
                if not a:
                    continue
                if low.startswith('ret:'):
                    if ret_piece:
                        raise SystemExit('two `ret:` atoms in one row: %r' % line)
                    ret_piece = True
                    lr_slot = int(a.split(':', 1)[1], 0)
                elif low.startswith('yield:'):
                    yield_heads.append(int(a.split(':', 1)[1], 16))
                elif low == 'dyn':
                    # 5c.46 AP-EA: the row's own exit is an INDIRECT transfer, so the pc it returns
                    # is computed at run time. The atom names no value - it asks the probe to STOP
                    # AFTER ONE DISPATCH and compare against the target the original computed.
                    dyn = True
                elif low == 'selfdc':
                    # 5c.46 AP-EB: the BODY pays the chunk's own decrementer costs (it reproduces the
                    # chunk's call-edge hand-over tests) and the row is exactly ONE dispatch. It is
                    # the yielding region's probe with no heads: the row's in-block callee LEAVES the
                    # chunk, so the pc it hands over is whatever the callee's dispatch ended at.
                    selfdc = True
                else:
                    stop = int(a, 16)
        if ret_piece and (ret != 'pc' or cont is not None or lr_slot is None):
            raise SystemExit('`ret:<off>` is only for a 4-column `pc` row: %r' % line)
        if yield_heads and (ret != 'pc' or cont is not None):
            raise SystemExit('`yield:` is only for a `pc` row with no continuation: %r' % line)
        if yield_heads and stop is not None:
            raise SystemExit('a row cannot name both a tail pc and a yield head: %r' % line)
        if dyn and ret != 'pc':
            raise SystemExit('`dyn` is only for a `pc` row: %r' % line)
        if dyn and stop is not None:
            raise SystemExit('a row cannot name both a boundary pc and `dyn`: %r' % line)
        if selfdc and ret != 'pc':
            raise SystemExit('`selfdc` is only for a `pc` row: %r' % line)
        if selfdc and stop is not None:
            raise SystemExit('a row cannot name both a boundary pc and `selfdc`: %r' % line)
        # 5c.46 AP-DJ: 8 -> 12, because a yielding region now also names the CALLEE of every in-block
        # call it contains (the chunk's in-chunk `bl` is a suspension point too). AP-DK raises it to 32:
        # a big region really does have many heads - fn_8046E890 has SEVENTEEN back edges and three
        # in-block calls, i.e. nineteen pcs the oracle must stop at. The heads are an inline compound
        # literal in the generated case, so the cap is a legibility limit, not an array bound.
        if len(yield_heads) > 32:
            raise SystemExit('more than 32 yield heads in one row: %r' % line)
        if len(set(yield_heads)) != len(yield_heads):
            raise SystemExit('duplicate yield head in one row: %r' % line)
        if stop is not None and ret != 'pc':
            raise SystemExit('only a `pc` row may name a boundary pc: %r' % line)
        if cont is not None:
            if ret != 'pc':
                raise SystemExit('only a `pc` row may name a continuation: %r' % line)
            if stop is None:
                raise SystemExit('a piece row needs its boundary pc (5th column): %r' % line)
            if cont == int(pc, 16):
                raise SystemExit('a piece cannot continue into itself: %r' % line)
            # THE REFUSAL THAT MATTERS: a call whose target is in the SAME chunk as the piece was
            # compiled as an in-chunk goto (`ctx->lr = <cont>; goto label_<target>;`), so the
            # original ran the callee INSIDE the same block and the chassis never dispatched it.
            # Splitting would add two dispatches (callee + continuation) that the original never
            # spent, and the oracle cannot stop mid-block to prove the piece. Same class as the
            # same-chunk tail call of 5c.46 AP-CP; refused here rather than measured as a failure.
            if chunk_base(int(pc, 16)) == chunk_base(stop):
                raise SystemExit('0x%s: the call target 0x%08X is in the SAME chunk - the callee '
                                 'ran inside the same block, so this call cannot be split'
                                 % (pc[2:], stop))
        if not re.match(r'^0x[0-9A-Fa-f]{8}$', pc):
            raise SystemExit('bad pc %r' % pc)
        if ret not in INT_TYPES + FLOAT_TYPES + ('void', 'pc'):
            raise SystemExit('bad return type %r' % ret)
        arglist = [] if args.lower() == 'none' else args.split(',')
        for a in arglist:
            if a not in INT_TYPES + FLOAT_TYPES:
                raise SystemExit('bad arg type %r' % a)
        rows.append({'pc': int(pc, 16), 'fn': fn, 'ret': ret, 'args': arglist, 'tail': stop,
                     'cont': cont, 'ret_piece': ret_piece, 'lr_slot': lr_slot,
                     'yield': yield_heads, 'dyn': dyn, 'selfdc': selfdc})
    if len({r['pc'] for r in rows}) != len(rows):
        raise SystemExit('duplicate pc in manifest')
    return rows


def render(rows):
    # 5c.46 AP-CP: `pc` is a body that RETURNS the guest pc to continue at (a tail call, and later a
    # continuation). Its C return type is u32; the case hands it to the chassis instead of using lr.
    C_TYPE = {'pc': 'u32'}
    decls = ['/* Generated by tools/port_native.py from port/native/manifest.tsv - do not edit. */',
             '#ifndef TLS_NATIVE_DECLS_H', '#define TLS_NATIVE_DECLS_H', '']
    for r in rows:
        params = ', '.join(['CPUState* cpu'] + r['args'])
        decls.append('extern %s %s(%s);' % (C_TYPE.get(r['ret'], r['ret']), r['fn'], params))
    decls.append('')
    decls.append('/* Provided by host_runner.c: dolrecomp_call_original is a static inline in')
    decls.append(' * generated.h, which this translation unit does not include. */')
    decls.append('extern int tls_oracle_call_original(CPUState* ctx, u32 address);')
    decls.append('')
    decls.append('/* 5c.46 AP-CK: the store-sound acceptance protocol. probe() runs the ORIGINAL in')
    decls.append(' * a scratch CPUState at ENTRY state with the guest-write journal armed, captures its')
    decls.append(' * stores, rolls them back, charges its blocks/cycles (TLS_NATIVE_CHARGE) and arms')
    decls.append(' * the journal for the native body; verify() compares the native body\'s r3 (or')
    decls.append(' * fpr1) AND its stores against the original\'s. Both are no-ops unless')
    decls.append(' * TLS_NATIVE_CHECK / TLS_NATIVE_CHARGE / TLS_NATIVE_TRACE is set. */')
    decls.append('extern int  tls_native_probe(CPUState* ctx, u32 pc);')
    decls.append('extern int  tls_native_probe_tail(CPUState* ctx, u32 pc, u32 stop_pc);')
    decls.append('/* 5c.46 AP-CS: the probe every `pc` row uses. It also stops when the run comes back\n'
                 ' * to the DISPATCH lr - a piece whose caller is in the SAME chunk returns there, and\n'
                 ' * without the stop the oracle chained into the caller and over-charged (fn_80490E38:\n'
                 ' * 3 blocks per call that the original never spent). */')
    decls.append('extern int  tls_native_probe_piece(CPUState* ctx, u32 pc, u32 stop_pc);')
    decls.append('/* 5c.46 AP-DE: the probe a RETURNING piece uses (the manifest\'s 5th-column `ret`).\n'
                 ' * The piece ends in `blr` and returns the caller\'s lr from the frame, so its target is\n'
                 ' * data-dependent; the piece IS one block, so the oracle runs that block and stops, and\n'
                 ' * gives one block back when the target stayed in the piece\'s own chunk. Without it the\n'
                 ' * oracle chained into a same-chunk caller and journaled ITS stores as the piece\'s\n'
                 ' * (measured: 303 523 wrong pc over 16 rows). */')
    decls.append('extern int  tls_native_probe_piece_return(CPUState* ctx, u32 pc, u32 lr_slot);')
    decls.append('/* 5c.46 AP-DI: the probe a LOOP REGION uses (`yield:<head>` in the manifest).\n'
                 ' * The body hands the loop head to the chassis at the back edge, behind the chunk\'s own\n'
                 ' * `downcount <= -BUDGET` test, so the probe stops the original at EVERY head the row names\n'
                 ' * (guard = 0: the suspension it stopped at is one the chassis was going to dispatch\n'
                 ' * anyway) and charges NO cycles - the body already paid the chunk\'s own per-block costs,\n'
                 ' * which is the only way the hand-over test can fire at the same iteration the original\n'
                 ' * did. `lr_slot` is `ret:<off>` when the same row can also return (>= 0), else -1.\n'
                 ' * A same-chunk head gets NO tail credit: a tail call was a goto in the original, this\n'
                 ' * is a dispatch the original really spent. */')
    decls.append('extern int  tls_native_probe_loops(CPUState* ctx, u32 pc, const u32* heads, '
                 'int nheads, int lr_slot);')
    decls.append('/* 5c.46 AP-EA: the probe a DYNAMIC-EXIT row uses (`dyn` in the manifest). A piece\n'
                 ' * whose own exit is an INDIRECT transfer (`bctrl`/`bctr`) computes its target at\n'
                 ' * run time, so no pc can be named - but the chunk\'s own text for the transfer is an\n'
                 ' * unconditional `ctx->pc = target; return;`, so the original\'s dispatch ends THERE\n'
                 ' * whatever the target is. The probe therefore stops after ONE dispatch and\n'
                 ' * verify_piece compares the body\'s pc against `pc_end`, the target the original\n'
                 ' * computed. `lr_slot` is `ret:<off>` when the same row can also return (>= 0), else -1.\n'
                 ' * No block credit: the bctrl ends the original\'s block even for a same-chunk target\n'
                 ' * (the chunk does not goto a computed pc), so both worlds dispatch the target. */')
    decls.append('extern int  tls_native_probe_dyn(CPUState* ctx, u32 pc, int lr_slot);')
    decls.append('extern void tls_native_verify(CPUState* ctx, u32 pc, u32 value, int ret_kind);')
    decls.append('/* 5c.46 AP-CQ: the check a `pc` row needs. Compares the pc the body decided to')
    decls.append(' * continue at against the pc the ORIGINAL\'s block actually ended at (the')
    decls.append(' * sentinel means "it returned", so the body\'s cpu->lr is the expected value), then')
    decls.append(' * - when the piece ended at a call - the lr the callee returns through. Before this')
    decls.append(' * a `pc` row was checked on memory only: a wrong tail target, a wrong continuation')
    decls.append(' * or a wrong lr was invisible to the run. */')
    decls.append('extern void tls_native_verify_piece(CPUState* ctx, u32 pc, u32 next_pc, u32 expected_lr);')
    decls.append('/* 5c.46 AP-CR: THE IN-BLOCK GUEST CALL. A `bl` whose target is in the SAME chunk was')
    decls.append(' * compiled as `ctx->lr = <cont>; goto label_<callee>;` - the callee ran INSIDE the')
    decls.append(' * caller\'s block and the chassis never dispatched it. A migrated body does the same')
    decls.append(' * thing by calling this: it runs the generated chunk at the callee pc in the CALLER\'s')
    decls.append(' * own block, the callee\'s `blr` comes back through the oracle sentinel, and the')
    decls.append(' * helper restores lr and downcount (so the row\'s charge stays the only accounting).')
    decls.append(' * Use it at EVERY in-chunk call site; port_split_bl.py --rows prints them in order,')
    decls.append(' * and --check-rows fails a row whose body is missing one. Refuses (exit 4) if the')
    decls.append(' * callee leaves its chunk: then the original block ended there and the row needs')
    decls.append(' * pieces, not an in-block call. */')
    decls.append('extern void tls_native_guest_call(CPUState* ctx, u32 callee_pc);')
    decls.append('/* 5c.46 AP-DI: the same call, reporting the cycles the callee\'s own chunks burned.\n'
                 ' * `tls_native_guest_call` restores ctx->downcount; a YIELDING region pays the\n'
                 ' * decrementer itself, so it pays the callee\'s cycles through this one instead. */')
    decls.append('extern s64 tls_native_guest_call_cycles(CPUState* ctx, u32 callee_pc);')
    decls.append('/* 5c.46 AP-DJ: the in-chunk `bl` is a SUSPENSION POINT, and a YIELDING region must honour\n'
                 ' * it. The chunk emits `ctx->lr = <cont>; if (downcount <= -BUDGET) { pc = <callee>;\n'
                 ' * return; } goto label_<callee>;` - so the original\'s enclosing dispatch ENDS at the\n'
                 ' * callee, both at the call itself and wherever the CALLEE\'s back edges suspend it.\n'
                 ' * This variant runs ONE dispatch of the callee, reports its cycles (the caller pays\n'
                 ' * them) and returns the pc the body must hand over, or 0 when the callee returned. */')
    decls.append('extern u32 tls_native_guest_call_yield(CPUState* ctx, u32 callee_pc, s64* cycles);')
    decls.append('/* 5c.46 AP-DL: THE CALL\'S OTHER HALF - ITS RETURN. A callee\'s ordinary `blr` routes\n'
                 ' * through `return_dispatch_<chunk>`, which tests the decrementer BEFORE it resumes at\n'
                 ' * `label_<continuation>`, so a yielding body must reproduce that test: when it fires the\n'
                 ' * ORIGINAL\'s dispatch ended at the CONTINUATION and the body hands that pc over. Pass the\n'
                 ' * call site\'s continuation (site + 4). Returns 1 when the body must hand it over.\n'
                 ' * Counted in [NativeCont], because a test that never fired is not evidence. */')
    decls.append('extern int  tls_native_call_continuation(CPUState* ctx, u32 cont);')
    decls.append('/* The run summary\'s in-block half: which callee pcs ran inside a body, how often, and')
    decls.append(' * how many chunk dispatches each absorbed. Silent when no body made one. */')
    decls.append('extern void tls_native_inline_summary(void);')
    decls.append('extern void tls_native_charge(int blocks);   /* SIGNED: a fresh-slice dispatch gives one back */')
    decls.append('extern u32 g_native_charged_chained_calls;')
    decls.append('/* The downcount an oracle run starts from, and the threshold the recompiled chunks use')
    decls.append(' * to decide whether a block may continue past a return. See host_runner.c:')
    decls.append(' * tls_oracle_downcount() - a fresh decrementer let the oracle chain into the')
    decls.append(' * caller and report ITS r3, which is what made three calls disagree with the native. */')
    decls.append('extern s64 tls_oracle_chain_threshold(void);')
    decls.append('extern s64 tls_oracle_downcount(void);')
    decls.append('')
    decls += ['#endif /* TLS_NATIVE_DECLS_H */', '']

    cases = ['/* Generated by tools/port_native.py - do not edit.',
             ' * One case per port/native/manifest.tsv row: run the native C instead of the',
             ' * recompiled PowerPC blocks. argc is fixed by the manifest signature.',
             ' *',
             ' * 5c.46 AP-CK: probe() runs BEFORE the native body and verify() AFTER it, in that',
             ' * order on purpose. The oracle re-runs the ORIGINAL against the shared guest RAM, so',
             ' * it has to see the call\'s ENTRY memory; probe() journals the original\'s stores and',
             ' * rolls them back, and verify() compares the native body\'s stores against them. The',
             ' * AP-CJ shape (body first, oracle second) was harmless only because the pilot never',
             ' * wrote memory. */']
    for r in rows:
        # 5c.46 AP-CK follow-up: the PowerPC ABI puts integer arguments in r3..r10 and floating-point
        # arguments in f1..f13 INDEPENDENTLY, so a mixed signature (u32,f32,u32) takes r3, f1, r4 -
        # not three consecutive register numbers. Three pilot functions were blocked on this before
        # the generator counted the two files separately; keep them separate.
        call = ['ctx']
        n_int = 0
        n_f32 = 0
        for a in r['args']:
            if a in FLOAT_TYPES:
                call.append('ctx->fpr[%d]' % (1 + n_f32))
                n_f32 += 1
            else:
                call.append('ctx->gpr[%d]' % (3 + n_int))
                n_int += 1
        cases.append('        case 0x%08X: {   /* %s -> native C */' % (r['pc'], r['fn']))
        if r['ret'] != 'pc':
            cases.append('            tls_native_probe(ctx, 0x%08Xu);' % r['pc'])
        else:
            # A `pc` row decides WHERE the guest goes next, so the check is that pc (and, for a call
            # piece, the lr the callee returns through) - not r3, which a `pc` row does not compute.
            #
            # 5c.46 AP-CP: a TAIL call (`b <symbol>`) leaves lr alone, so the probe is told the tail
            # target: it stops the oracle exactly where the original's block ended, and gives one
            # block back when that target is in the SAME chunk (there the original's `b` was an
            # in-chunk goto and the callee ran inside the same block, while the native case makes the
            # chassis dispatch it).
            #
            # 5c.46 AP-CQ: a CALL piece (`bl`, 6 columns) sets lr = the continuation first, so the
            # plain probe is used - the oracle stops at the chunk boundary, which IS the callee pc -
            # and the row's 6th column is checked against ctx->lr. Its target is guaranteed to be in
            # another chunk by load(), which is what makes "leaves the chunk" the right stop.
            # 5c.46 AP-CS: EVERY `pc` row uses the piece probe - the `pc`/'piece' probes also stop
            # when the run comes back to the DISPATCH's lr, which is the only thing that makes a
            # piece whose caller lives in the same chunk verifiable (and exactly charged). A row with
            # a 5th column keeps its explicit boundary pc; one without passes 0.
            # 5c.46 AP-DE: a RETURNING piece (`ret`) has no boundary pc to name - its target is the
            # caller's lr read from the frame - so it uses the one-block probe instead.
            # 5c.46 AP-DI: a row that NAMES a loop head hands it over at the back edge, so the probe
            # stops the original at that head - and pays no block credit for it, unlike a same-chunk
            # TAIL (there the original's `b` was a goto; here the original DID suspend at the head and
            # the chassis DID dispatch it). The body also pays the chunk's own decrementer costs, so
            # the probe must not charge the oracle's cycles a second time; that is
            # tls_native_probe_loops, the only probe with both behaviours.
            if r['yield']:
                cases.append('            tls_native_probe_loops(ctx, 0x%08Xu, (const u32[]){%s}, '
                             '%du, %d);'
                             % (r['pc'], ','.join('0x%08Xu' % h for h in r['yield']),
                                len(r['yield']), r['lr_slot'] if r['ret_piece'] else -1))
            elif r['dyn']:
                # 5c.46 AP-EA: the row's exit is an indirect transfer, so the stop is ONE dispatch and
                # the pc to compare is the target the original computed.
                cases.append('            tls_native_probe_dyn(ctx, 0x%08Xu, %d);'
                             % (r['pc'], r['lr_slot'] if r['ret_piece'] else -1))
            elif r['selfdc']:
                # 5c.46 AP-EB: the body pays its own cycle costs (an in-block callee LEAVES the chunk,
                # so the original's dispatch ends at whatever pc that callee's first dispatch ended
                # at) - the yielding probe with NO heads: one dispatch, no block credit, no cycle
                # charge, and the pc compared is the one the ORIGINAL's own dispatch stopped at.
                cases.append('            tls_native_probe_loops(ctx, 0x%08Xu, NULL, 0, %d);'
                             % (r['pc'], r['lr_slot'] if r['ret_piece'] else -1))
            else:
                cases.append('            %s(ctx, 0x%08Xu%s);'
                             % ('tls_native_probe_piece_return' if r['ret_piece']
                                else 'tls_native_probe_piece', r['pc'],
                                ', %uu' % r['lr_slot'] if r['ret_piece']
                                else (', 0x%08Xu' % r['tail']) if r['tail'] is not None
                                else ', 0u'))
            cases.append('            const u32 next_pc = (u32)%s(%s);' % (r['fn'], ', '.join(call)))
            cases.append('            tls_native_verify_piece(ctx, 0x%08Xu, next_pc, %s);'
                         % (r['pc'], ('0x%08Xu' % r['cont']) if r['cont'] is not None else '0u'))
            cases.append('            ctx->pc = next_pc;')
            cases.append('            return 1;')
            cases.append('        }')
            continue
        if r['ret'] == 'void':
            # A void body that returns its result in r3 without declaring it: the manifest's
            # column is the contract, so void rows are compared on memory only (r3 is whatever
            # the body left there, which the ABI says is not part of the result).
            cases.append('            %s(%s);' % (r['fn'], ', '.join(call)))
            cases.append('            tls_native_verify(ctx, 0x%08Xu, 0u, 2);' % r['pc'])
        elif r['ret'] == 'f64':
            # A DOUBLE result is the full 64 bits of fpr1 - `f32` would truncate it and a 1-ulp
            # difference in a double is invisible in a float compare, so it gets its own kind.
            cases.append('            ctx->fpr[1] = (double)%s(%s);' % (r['fn'], ', '.join(call)))
            cases.append('            tls_native_verify(ctx, 0x%08Xu, 0u, 3);' % r['pc'])
        elif r['ret'] in FLOAT_TYPES:
            cases.append('            ctx->fpr[1] = (double)%s(%s);' % (r['fn'], ', '.join(call)))
            cases.append('            tls_native_verify(ctx, 0x%08Xu, 0u, 1);' % r['pc'])
        else:
            cases.append('            const u32 r = (u32)%s(%s);' % (r['fn'], ', '.join(call)))
            cases.append('            ctx->gpr[3] = r;')
            cases.append('            tls_native_verify(ctx, 0x%08Xu, r, 0);' % r['pc'])
        cases.append('            ctx->pc = ctx->lr;')
        cases.append('            return 1;')
        cases.append('        }')
    cases.append('')
    return '\n'.join(decls) + '\n', '\n'.join(cases) + '\n'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--check', action='store_true',
                    help='exit 1 if the generated files are out of date')
    args = ap.parse_args()
    rows = load()
    decls, cases = render(rows)
    if args.check:
        stale = []
        for path, want in ((DECLS, decls), (CASES, cases)):
            have = path.read_text(encoding='utf-8') if path.exists() else None
            if have != want:
                stale.append(path.name)
        if stale:
            print('out of date: %s - run python tools/port_native.py' % ', '.join(stale))
            return 1
        return 0
    DECLS.write_text(decls, encoding='utf-8', newline='\n')
    CASES.write_text(cases, encoding='utf-8', newline='\n')
    print('port_native: %d native replacement(s) -> %s, %s'
          % (len(rows), DECLS.name, CASES.name))
    return 0


if __name__ == '__main__':
    sys.exit(main())
